#ifndef _TEXTTEMPLATOR_LEXER_COMMON_H_
#define _TEXTTEMPLATOR_LEXER_COMMON_H_


#include <cstddef>

#include "texttemplator/Alias.h"
#include "texttemplator/Position.h"


enum class Environment { TEXT, TMPL_COMMENT, CONTROL, EOS };

struct TextPosition: public Position {
public:
    std::size_t m_index;

    TextPosition(): Position(1, 1), m_index(0) {}

    void set(const TextPosition& position) {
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
