#include "texttemplator/lexer/TextReader.h"
#include "texttemplator/Util.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"

TextReader::TextReader(Position& position,
                       std::vector<std::unique_ptr<Token>>* token_list_ptr,
                       const std::string& text,
                       const std::string& comment_block_start,
                       const std::string& control_block_start,
                       const std::string& expression_start):
    m_position(position), m_token_list_ptr(token_list_ptr), m_text(text), m_comment_start(comment_block_start),
    m_control_start(control_block_start), m_expression_start(expression_start) {}

std::size_t TextReader::is_token_at(const std::string& token_text, std::size_t index) {
    std::size_t supposive_end = index + token_text.size();
    if (supposive_end > m_text.size()) {
        return static_cast<std::size_t>(0);
    }
    bool eq = substr_eq(token_text, m_text, index, supposive_end);
    return eq ? supposive_end - index : 0;
}

void TextReader::consume_token(Position& position, TokenType type, std::size_t length) {
    m_token_list_ptr->push_back(std::make_unique<Token>(type, position.m_line, position.m_column));
    position.m_index += length;
    position.m_column += length;
}

std::tuple<TokenType, std::size_t> TextReader::search_token(Position& position) {
    TokenType type = TokenType::UNDEFINED;
    std::size_t token_length;

    for (; position.m_index < m_text.size(); ++position.m_index) {
        token_length = is_token_at(NEWLINE, position.m_index);
        if (token_length > 0) {
            position.m_index += token_length;
            ++position.m_line;
            position.m_column = 1;
        }

        token_length = is_token_at(m_comment_start, position.m_index);
        if (token_length > 0) {
            type = TokenType::TMPL_COMMENT_OPEN;
            break;
        }

        token_length = is_token_at(m_control_start, position.m_index);
        if (token_length > 0) {
            type = TokenType::BLOCK_OPEN;
            break;
        }

        token_length = is_token_at(m_expression_start, position.m_index);
        if (token_length > 0) {
            type = TokenType::EXPR_OPEN;
            break;
        }

        ++position.m_column;
    }

    return std::tuple<TokenType, std::size_t>(type, token_length);
}

Environment TextReader::read() {
    Position p = m_position;
    Environment environment;

    auto result = search_token(p);

    TokenType type = std::get<0>(result);
    std::size_t token_length = std::get<1>(result);

    std::string&& text = m_text.substr(m_position.m_index, p.m_index - m_position.m_index);
    m_token_list_ptr->push_back(std::make_unique<TextContentToken>(TokenType::TEXT,
                                                                   m_position.m_line,
                                                                   m_position.m_column, text));

    switch (type) {
        case TokenType::TMPL_COMMENT_OPEN:
            consume_token(p, TokenType::TMPL_COMMENT_OPEN, token_length);
            environment = Environment::TMPL_COMMENT;
            break;
        case TokenType::BLOCK_OPEN:
            consume_token(p, TokenType::BLOCK_OPEN, token_length);
            environment = Environment::CONTROL;
            break;
        case TokenType::EXPR_OPEN:
            consume_token(p, TokenType::EXPR_OPEN, token_length);
            environment = Environment::CONTROL;
            break;
        default:
            environment = Environment::EOS;
    }

    m_position.set(p);
    return environment;
}
