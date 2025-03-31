#ifndef _TEXTTEMPLATOR_LEXER_COMMON_H_
#define _TEXTTEMPLATOR_LEXER_COMMON_H_


#include "texttemplator/Alias.h"
#include <cstddef>


enum class Environment { TEXT, TMPL_COMMENT, CONTROL, EOS, ERROR };

struct Position {
public:
    std::size_t m_column;
    std::size_t m_index;
    std::size_t m_line;

    Position(): m_column(1), m_index(0), m_line(1) {}

    void set(const Position& position) {
        m_column = position.m_column;
        m_index = position.m_index;
        m_line = position.m_line;
    }

    void inc_col(ts_t length = 1) {
        m_index += length;
        m_column += length;
    }

    void inc_line() {
        ++m_index;
        ++m_line;
        m_column = 1;
    }
};


#endif // !_TEXTTEMPLATOR_LEXER_COMMON_H_
