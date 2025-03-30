#include "texttemplator/lexer/NumberConsumer.h"

#include "texttemplator/Alias.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/lexer/TokenType.h"


NumberConsumer::NumberConsumer(token_list_t* token_list_ptr, const std::string& text):
    Consumer(token_list_ptr, text) {}

i64_t NumberConsumer::parse_int(Position& position, bool& is_float) {
    Position p = position;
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

dbl_t NumberConsumer::parse_decimal(Position& position, i64_t int_part) {
    Position p = position;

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

TokenType NumberConsumer::consume(Position& position) {
    Position p = position;

    bool is_float;
    i64_t int_part = parse_int(p, is_float);

    if (int_part < 0) {
        return TokenType::UNDEFINED;
    }

    if (is_float) {
        dbl_t float_result = parse_decimal(p, int_part);
        if (float_result < 0) {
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

    position.set(p);
    return is_float ? TokenType::FLOAT_LIT : TokenType::INT_LIT;
}
