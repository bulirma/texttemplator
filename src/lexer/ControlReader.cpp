#include "texttemplator/lexer/ControlReader.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/lexer/TokenType.h"

ControlReader::ControlReader(Position& position,
                             token_list_t* token_list_ptr,
                             const std::string& text,
                             const std::string& control_block_end,
                             const std::string& expression_end):
    Reader(position, token_list_ptr, text),
    m_control_end(control_block_end),
    m_expression_end(expression_end),
    m_trim_control_end(MINUS_CHAR + control_block_end),
    m_trim_expression_end(MINUS_CHAR + expression_end),
    m_word_consumer(token_list_ptr, text),
    m_char_consumer(token_list_ptr, text),
    m_number_consumer(token_list_ptr, text) {}

bool ControlReader::consume_end(Position& position) {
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

    m_position.m_index += token_length;
    m_position.m_column += token_length;

    return found_end;
}

void ControlReader::consume_white_space(Position& position) {
    for (; position.m_index < m_text.size(); ++position.m_index) {
        char character = m_text[position.m_index];
        if (!std::isspace(character)) {
            break;
        }
        if (is_token_at(NEWLINE, position.m_index)) {
            ++position.m_line;
            position.m_column = 1;
        } else {
            ++position.m_column;
        }
    }
}

void ControlReader::consume_line(Position& position) {
    for (; position.m_index < m_text.size(); ++position.m_index) {
        if (is_token_at(NEWLINE, position.m_index)) {
            ++position.m_line;
            position.m_column = 1;
            break;
        }
        ++position.m_column;
    }
}

bool ControlReader::consume_string(Position& position) {
    // TODO
    return false;
}

Environment ControlReader::read() {
    while (m_position.m_index < m_text.size()) {
        if (consume_end(m_position)) {
            return Environment::TEXT;
        }
        consume_white_space(m_position);
        //m_word_consumer

        // TODO
    }

    return Environment::EOS;
}
