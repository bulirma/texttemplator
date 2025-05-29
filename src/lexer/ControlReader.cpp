#include "texttemplator/lexer/ControlReader.h"

#include <new>
#include <stdexcept>

#include "texttemplator/exception/ParseException.h"
#include "texttemplator/exception/MemoryException.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/lexer/TokenType.h"

ControlReader::ControlReader(TextPosition& position,
                             token_list_t* token_list_ptr,
                             const std::string& text,
                             logger_ptr_t logger,
                             const std::string& newline,
                             const std::string& control_block_end,
                             const std::string& expression_end):
    Reader(position, token_list_ptr, text, logger, newline),
    m_control_end(control_block_end),
    m_expression_end(expression_end),
    m_trim_control_end(MINUS_CHAR + control_block_end),
    m_trim_expression_end(MINUS_CHAR + expression_end),
    m_word_consumer(token_list_ptr, text, logger),
    m_char_consumer(token_list_ptr, text, logger),
    m_number_consumer(token_list_ptr, text, logger) {}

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
        if (m_logger != nullptr) {
            m_logger->debug("found control environment end at {0} ({1}:{2})",
                            position.m_index, position.m_line, position.m_column);
            m_logger->trace("found token {0}", TokenTypeRepr[static_cast<ts_t>(type)]);
        }
        try {
            m_token_list_ptr->push_back(
                std::make_unique<Token>(type, m_position.m_line, m_position.m_column));
        } catch (const std::bad_alloc& e) {
            throw MemoryException::allocation_error_not_enough_memory(m_position, e.what());
        }
        m_position.inc_col(token_length);
    }

    return found_end;
}

void ControlReader::consume_white_space(TextPosition& position) {
    TextPosition origin = position;
    TextPosition newline_position;
    try {
        for (; position.m_index < m_text.size(); ++position.m_index) {
            char character = m_text[position.m_index];
            if (!std::isspace(character)) {
                break;
            }
            ts_t l = is_token_at(NEWLINE, position.m_index);
            if (l > 0) {
                if (m_logger != nullptr) {
                    m_logger->debug("detected new line at {0} ({1}:{2})",
                                    position.m_index, position.m_line, position.m_column);
                }
                newline_position.set(position);
                m_token_list_ptr->push_back(std::make_unique<TextContentToken>(
                    TokenType::NEWLINE, position.m_line, position.m_column));
                position.m_index += l - 1;
                ++position.m_line;
                position.m_column = 1;
            } else {
                ++position.m_column;
            }
        }
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(newline_position, e.what());
    }
    if (m_logger != nullptr && origin.m_index != position.m_index) {
        m_logger->trace("ignored white space at {0}-{1} ({2}:{3}-{4}:{5})",
                       origin.m_index, position.m_index, origin.m_line,
                       origin.m_column, position.m_line, position.m_column);
    }
}

void ControlReader::consume_line(TextPosition& position) {
    while (position.m_index < m_text.size()) {
        ts_t l = is_token_at(NEWLINE, position.m_index);
        if (l > 0) {
            break;
        }
        position.inc_col();
    }
}

bool ControlReader::consume_string(TextPosition& position) {
    TextPosition p = position;

    if (m_text[position.m_index] != SINGLE_QUOT_MARK_CHAR) {
        return false;
    }
    p.inc_col();

    if (m_logger != nullptr) {
        m_logger->debug("parsing string literal at {0} ({1}:{2})",
                        position.m_index, position.m_line, position.m_column);
    }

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
        ++p.m_column;
    }

    if (m_logger != nullptr) {
        m_logger->trace("parsed string literal at {0}-{1} ({2}:{3}-{4}:{5})",
                       position.m_index, p.m_index, position.m_line,
                       position.m_column, p.m_line, p.m_column);
    }

    ts_t length = p.m_index - position.m_index - 1;
    std::string text = m_text.substr(position.m_index + 1, length);

    try {
        m_token_list_ptr->push_back(std::make_unique<TextContentToken>(
            TokenType::STRING_LIT, m_position.m_line, m_position.m_column, text));
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(m_position, e.what());
    }

    p.inc_col();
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
    std::string text = m_text.substr(position.m_index, length);

    try {
        m_token_list_ptr->push_back(std::make_unique<TextContentToken>(
            TokenType::IDENTIFIER, m_position.m_line, m_position.m_column, text));
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(m_position, e.what());
    }

    if (m_logger != nullptr) {
        m_logger->debug("parsed identifier '{6}' at {0}-{1} ({2}:{3}-{4}:{5})",
                        position.m_index, p.m_index, position.m_line,
                        position.m_column, p.m_line, p.m_column,
                        text);
    }

    position.set(p);

    return true;
}

Environment ControlReader::read() {
    if (m_logger != nullptr) {
        m_logger->debug("begin reading in control environment at {0} ({1}:{2})",
                        m_position.m_index, m_position.m_line, m_position.m_column);
    }
    while (m_position.m_index < m_text.size()) {
        consume_white_space(m_position);

        if (consume_end(m_position)) {
            return Environment::TEXT;
        }

        TokenType type = m_word_consumer.consume(m_position);
        if (type == TokenType::COMMENT_LINE) {
            consume_line(m_position);
            continue;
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

        if (m_logger != nullptr) {
            m_logger->error("unrecognized token at {0} ({1}:{2})",
                            m_position.m_index, m_position.m_line, m_position.m_column);
        }
        throw ParseException::tokenization_error_undefined_token(m_position);
    }

    return Environment::EOS;
}
