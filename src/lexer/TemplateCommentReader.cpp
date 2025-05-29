#include "texttemplator/lexer/TemplateCommentReader.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/Reader.h"
#include "texttemplator/lexer/TokenType.h"
#include "texttemplator/lexer/TokenTextRepr.h"

TemplateCommentReader::TemplateCommentReader(TextPosition& position,
                                             token_list_t* token_list_ptr,
                                             const std::string& text,
                                             logger_ptr_t logger,
                                             const std::string& newline,
                                             const std::string& comment_block_end):
    Reader(position, token_list_ptr, text, logger, newline),
    m_comment_end(comment_block_end),
    m_trim_comment_end(MINUS_CHAR + comment_block_end) {}

std::tuple<TokenType, ts_t> TemplateCommentReader::search_token(TextPosition& position) {
    TokenType type = TokenType::UNDEFINED;
    ts_t token_length;

    for (; position.m_index < m_text.size(); ++position.m_index) {
        token_length = is_token_at(NEWLINE, position.m_index);
        if (token_length > 0) {
            position.m_index += token_length;
            ++position.m_line;
            position.m_column = 1;
        }

        token_length = is_token_at(m_trim_comment_end, position.m_index);
        if (token_length > 0) {
            type = TokenType::TRIM_TMPL_COMMENT_CLOSE;
            break;
        }

        token_length = is_token_at(m_comment_end, position.m_index);
        if (token_length > 0) {
            type = TokenType::TMPL_COMMENT_CLOSE;
            break;
        }

        ++position.m_column;
    }

    return std::tuple<TokenType, ts_t>(type, token_length);
}

Environment TemplateCommentReader::read() {
    TextPosition p = m_position;

    auto result = search_token(p);

    TokenType type = std::get<0>(result);
    ts_t token_length = std::get<1>(result);

    if (m_logger != nullptr) {
        m_logger->debug("template comment at {0} ({1}:{2})",
                        m_position.m_index, m_position.m_line, m_position.m_column);
        m_logger->trace("ignoring comment at {0}-{1} ({2}:{3}-{4}:{5})",
                        m_position.m_index, p.m_index, m_position.m_line,
                        m_position.m_column, p.m_line, p.m_column);
        m_logger->trace("found token {0}", TokenTypeRepr[static_cast<ts_t>(type)]);
    }

    if (type == TokenType::TRIM_TMPL_COMMENT_CLOSE) {
        consume_token(p, type, token_length);
    } else if (type != TokenType::UNDEFINED) {
        // ignore non trimming comment
        // manually update position
        p.m_index += token_length;
        p.m_column += token_length;
    }

    m_position.set(p);
    return type == TokenType::UNDEFINED ? Environment::EOS : Environment::TEXT;
}
