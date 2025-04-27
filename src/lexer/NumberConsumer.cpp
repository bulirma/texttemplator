#include "texttemplator/lexer/NumberConsumer.h"

#include <new>

#include "texttemplator/Alias.h"
#include "texttemplator/exception/MemoryException.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/lexer/TokenType.h"


NumberConsumer::NumberConsumer(token_list_t* token_list_ptr, const std::string& text, logger_ptr_t logger):
    Consumer(token_list_ptr, text, logger) {}

i64_t NumberConsumer::parse_int(TextPosition& position, bool& is_float) {
    TextPosition p = position;
    is_float = false;

    i64_t int_part = 0;

    for (; p.m_index < m_text.size(); ++p.m_index) {
        char digit = m_text[p.m_index];
        if (digit == UNDERSCORE_CHAR) { continue; }
        if (!std::isdigit(digit)) { 
            if (digit == DOT_CHAR) {
                is_float = true;
            }
            break;
        }

        i64_t summand = digit - '0';
        int_part *= 10;
        int_part += summand;
    }

    if (p.m_index == position.m_index) { 
        return -1;
    }

    p.m_column += p.m_index - position.m_index;
    position.set(p);

    return int_part;
}

dbl_t NumberConsumer::parse_decimal(TextPosition& position, i64_t int_part) {
    TextPosition p = position;

    dbl_t float_result = int_part;

    int order = 1;

    for (; p.m_index < m_text.size(); ++p.m_index) {
        char digit = m_text[p.m_index];
        if (digit == UNDERSCORE_CHAR) { continue; }
        if (!std::isdigit(digit)) { 
            break;
        }

        order *= 10;
        dbl_t summand = static_cast<dbl_t>(digit - '0') / order;
        float_result += summand;
    }

    if (p.m_index == position.m_index) { 
        return -1;
    }

    p.m_column += p.m_index - position.m_index;
    position.set(p);

    return float_result;
}

TokenType NumberConsumer::consume(TextPosition& position) {
    TextPosition p = position;

    bool is_float;
    i64_t int_part = parse_int(p, is_float);

    if (int_part < 0) {
        return TokenType::UNDEFINED;
    }

    if (m_logger != nullptr) {
        m_logger->debug("parsing number at {0} ({1}:{2})",
                        position.m_index, position.m_line, position.m_column);
    }

    try {
    if (is_float) {
        // manually shift by decimal dot character
        ++p.m_index;
        ++p.m_column;
        dbl_t float_result = parse_decimal(p, int_part);
        if (float_result < 0) {
            if (m_logger != nullptr) {
                m_logger->warn("decimal number at {0}-{1} ({2}:{3}-{4}:{5}) is missing the floating part",
                               position.m_index, p.m_index, position.m_line,
                               position.m_column, p.m_line, p.m_column);
            }
            return TokenType::UNDEFINED;
        }
        m_token_list_ptr->push_back(std::make_unique<FloatLitToken>(position.m_line,
                                                                    position.m_column,
                                                                    float_result));
    } else {
        m_token_list_ptr->push_back(std::make_unique<IntLitToken>(position.m_line,
                                                                  position.m_column,
                                                                  int_part));
    }
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(position, e.what());
    }

    if (m_logger != nullptr) {
        m_logger->trace("parsed number at {0}-{1} ({2}:{3}-{4}:{5})",
                        position.m_index, p.m_index, position.m_line,
                        position.m_column, p.m_line, p.m_column);
        m_logger->trace("found token {0}",
                        TokenTypeRepr[static_cast<ts_t>(is_float ? TokenType::FLOAT_LIT : TokenType::INT_LIT)]);
    }

    position.set(p);
    return is_float ? TokenType::FLOAT_LIT : TokenType::INT_LIT;
}
