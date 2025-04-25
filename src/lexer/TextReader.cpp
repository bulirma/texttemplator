#include "texttemplator/Alias.h"
#include "texttemplator/lexer/TextReader.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/Reader.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"
#include "texttemplator/lexer/TokenTextRepr.h"

TextReader::TextReader(TextPosition& position,
                       token_list_t* token_list_ptr,
                       const std::string& text,
                       logger_ptr_t logger,
                       const std::string& comment_block_start,
                       const std::string& control_block_start,
                       const std::string& expression_start):
    Reader(position, token_list_ptr, text, logger),
    m_comment_start(comment_block_start),
    m_control_start(control_block_start),
    m_expression_start(expression_start),
    m_trim_comment_start(comment_block_start + MINUS_CHAR),
    m_trim_control_start(control_block_start + MINUS_CHAR),
    m_trim_expression_start(expression_start + MINUS_CHAR) {}


std::tuple<TokenType, ts_t> TextReader::search_token(TextPosition& position) {
    TokenType type = TokenType::UNDEFINED;
    ts_t token_length;

    for (; position.m_index < m_text.size(); ++position.m_index) {
        token_length = is_token_at(NEWLINE, position.m_index);
        if (token_length > 0) {
            position.m_index += token_length;
            ++position.m_line;
            position.m_column = 1;
        }

        token_length = is_token_at(m_trim_comment_start, position.m_index);
        if (token_length > 0) {
            type = TokenType::TRIM_TMPL_COMMENT_OPEN;
            break;
        }

        token_length = is_token_at(m_comment_start, position.m_index);
        if (token_length > 0) {
            type = TokenType::TMPL_COMMENT_OPEN;
            break;
        }

        token_length = is_token_at(m_trim_control_start, position.m_index);
        if (token_length > 0) {
            type = TokenType::TRIM_BLOCK_OPEN;
            break;
        }

        token_length = is_token_at(m_control_start, position.m_index);
        if (token_length > 0) {
            type = TokenType::BLOCK_OPEN;
            break;
        }

        token_length = is_token_at(m_trim_expression_start, position.m_index);
        if (token_length > 0) {
            type = TokenType::TRIM_EXPR_OPEN;
            break;
        }

        token_length = is_token_at(m_expression_start, position.m_index);
        if (token_length > 0) {
            type = TokenType::EXPR_OPEN;
            break;
        }

        ++position.m_column;
    }

    return std::tuple<TokenType, ts_t>(type, token_length);
}

Environment TextReader::read() {
    TextPosition p = m_position;
    Environment environment;

    auto result = search_token(p);

    TokenType type = std::get<0>(result);
    ts_t token_length = std::get<1>(result);

    if (m_logger != nullptr) {
        m_logger->debug("reading text at {0} (l: {1}, c: {2})",
                        m_position.m_index, m_position.m_line, m_position.m_column);
        m_logger->trace("found text at {0} (l: {1}, c: {2}), ending at {3} (l: {4}, c: {5})",
                        m_position.m_index, m_position.m_line, m_position.m_column,
                        p.m_index, p.m_line, p.m_column);
        m_logger->trace("found token {0}", TokenTypeRepr[static_cast<ts_t>(type)]);
    }

    std::string&& text = m_text.substr(m_position.m_index, p.m_index - m_position.m_index);
    m_token_list_ptr->push_back(std::make_unique<TextContentToken>(TokenType::TEXT,
                                                                   m_position.m_line,
                                                                   m_position.m_column, text));

    switch (type) {
        case TokenType::TMPL_COMMENT_OPEN:
        case TokenType::TRIM_TMPL_COMMENT_OPEN:
            environment = Environment::TMPL_COMMENT;
            break;
        case TokenType::BLOCK_OPEN:
        case TokenType::TRIM_BLOCK_OPEN:
        case TokenType::EXPR_OPEN:
        case TokenType::TRIM_EXPR_OPEN:
            environment = Environment::CONTROL;
            break;
        default:
            environment = Environment::EOS;
            break;
    }

    if (type == TokenType::TMPL_COMMENT_OPEN) {
        // ignore non trimming comment
        // manually update position
        p.m_index += token_length;
        p.m_column += token_length;
    } else if (type != TokenType::UNDEFINED) {
        consume_token(p, type, token_length);
    }

    m_position.set(p);
    return environment;
}
