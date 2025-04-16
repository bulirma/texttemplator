#include "texttemplator/lexer/TemplateCommentReader.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/Reader.h"
#include "texttemplator/lexer/TokenType.h"
#include "texttemplator/lexer/TokenTextRepr.h"

TemplateCommentReader::TemplateCommentReader(Position& position,
                                             token_list_t* token_list_ptr,
                                             const std::string& text,
                                             logger_ptr_t logger,
                                             const std::string& comment_block_end):
    Reader(position, token_list_ptr, text, logger),
    m_comment_end(comment_block_end),
    m_trim_comment_end(MINUS_CHAR + comment_block_end) {}

std::tuple<TokenType, ts_t> TemplateCommentReader::search_token(Position& position) {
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
    Position p = m_position;

    auto result = search_token(p);

    TokenType type = std::get<0>(result);
    ts_t token_length = std::get<1>(result);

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
