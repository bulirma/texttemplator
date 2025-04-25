#include "texttemplator/lexer/ControlReader.h"

#include <stdexcept>

#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/lexer/TokenType.h"

ControlReader::ControlReader(TextPosition& position,
                             token_list_t* token_list_ptr,
                             const std::string& text,
                             logger_ptr_t logger,
                             const std::string& control_block_end,
                             const std::string& expression_end):
    Reader(position, token_list_ptr, text, logger),
    m_control_end(control_block_end),
    m_expression_end(expression_end),
    m_trim_control_end(MINUS_CHAR + control_block_end),
    m_trim_expression_end(MINUS_CHAR + expression_end),
    m_word_consumer(token_list_ptr, text),
    m_char_consumer(token_list_ptr, text),
    m_number_consumer(token_list_ptr, text) {}

std::tuple<TokenType, ts_t> ControlReader::search_token([[maybe_unused]] TextPosition& position) {
    throw std::logic_error("Not implemented (shouldn't be used for class ControlReader)");
}

bool ControlReader::consume_end(TextPosition& position) {
    TokenType type = TokenType::UNDEFINED;
    ts_t token_length = 0;
    if (is_token_at(m_control_end, position.m_index)) {
        type = TokenType::BLOCK_CLOSE;
        token_length = m_control_end.size();
    } else if (is_token_at(m_expression_end, position.m_index)) {
        type = TokenType::EXPR_CLOSE;
        token_length = m_expression_end.size();
    } else if (is_token_at(m_trim_control_end, position.m_index)) {
        type = TokenType::TRIM_BLOCK_CLOSE;
        token_length = m_trim_control_end.size();
    } else if (is_token_at(m_trim_expression_end, position.m_index)) {
        type = TokenType::TRIM_EXPR_CLOSE;
        token_length = m_trim_expression_end.size();
    }

    bool found_end = type != TokenType::UNDEFINED;

    if (found_end) {
        m_token_list_ptr->push_back(
            std::make_unique<Token>(type, m_position.m_line, m_position.m_column));
    }

    m_position.inc_col(token_length);

    return found_end;
}

void ControlReader::consume_white_space(TextPosition& position) {
    for (; position.m_index < m_text.size(); ++position.m_index) {
        char character = m_text[position.m_index];
        if (!std::isspace(character)) {
            break;
        }
        ts_t l = is_token_at(NEWLINE, position.m_index);
        if (l > 0) {
            m_token_list_ptr->push_back(std::make_unique<TextContentToken>(TokenType::NEWLINE,
                                                                           position.m_line,
                                                                           position.m_column));
            position.m_index += l - 1;
            ++position.m_line;
            position.m_column = 1;
        } else {
            ++position.m_column;
        }
    }
}

void ControlReader::consume_line(TextPosition& position) {
    for (; position.m_index < m_text.size(); ++position.m_index) {
        ts_t l = is_token_at(NEWLINE, position.m_index);
        if (l > 0) {
            m_token_list_ptr->push_back(std::make_unique<TextContentToken>(TokenType::NEWLINE,
                                                                           position.m_line,
                                                                           position.m_column));
            position.m_index += l;
            ++position.m_line;
            position.m_column = 1;
            break;
        }
        ++position.m_column;
    }
}

bool ControlReader::consume_string(TextPosition& position) {
    TextPosition p = position;

    if (m_text[position.m_index] != SINGLE_QUOT_MARK_CHAR) {
        return false;
    }
    p.inc_col();

    for (; p.m_index < m_text.size(); ++p.m_index) {
        ts_t l = is_token_at(NEWLINE, p.m_index);
        if (l > 0) {
            p.m_index += l;
            ++p.m_line;
            p.m_column = 1;
        }
        if (m_text[p.m_index] == SINGLE_QUOT_MARK_CHAR && m_text[p.m_index - 1] != BACKSLASH_CHAR) {
            break;
        }
        ++position.m_column;
    }

    ts_t length = p.m_index - position.m_index + 1;
    std::string text = m_text.substr(position.m_index + 1, length);

    m_token_list_ptr->push_back(std::make_unique<TextContentToken>(TokenType::STRING_LIT,
                                                                   m_position.m_line,
                                                                   m_position.m_column, text));

    position.set(p);

    return true;
}

bool ControlReader::consume_identifier(TextPosition& position) {
    TextPosition p = position;

    for (; p.m_index < m_text.size(); ++p.m_index) {
        if (!(isalnum(m_text[p.m_index]) || m_text[p.m_index] == UNDERSCORE_CHAR)) {
            break;
        }
    }

    if (p.m_index == position.m_index) {
        return false;
    }

    ts_t length = p.m_index - position.m_index;
    p.m_column += length;
    std::string text = m_text.substr(position.m_index + 1, length);

    m_token_list_ptr->push_back(std::make_unique<TextContentToken>(TokenType::IDENTIFIER,
                                                                   m_position.m_line,
                                                                   m_position.m_column, text));

    position.set(p);

    return true;
}

Environment ControlReader::read() {
    while (m_position.m_index < m_text.size()) {
        if (consume_end(m_position)) {
            return Environment::TEXT;
        }
        consume_white_space(m_position);

        TokenType type = m_word_consumer.consume(m_position);
        if (type == TokenType::COMMENT_LINE) {
            consume_line(m_position);
        }
        if (type != TokenType::UNDEFINED) {
            continue;
        }

        if (m_char_consumer.consume(m_position) != TokenType::UNDEFINED) {
            continue;
        }

        if (m_number_consumer.consume(m_position) != TokenType::UNDEFINED) {
            continue;
        }

        if (consume_string(m_position)) {
            continue;
        }

        if (consume_identifier(m_position)) {
            continue;
        }

        // TODO: throw exception
        //return Environment::ERROR;
    }

    return Environment::EOS;
}
