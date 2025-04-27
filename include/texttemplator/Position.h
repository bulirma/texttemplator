#ifndef _TEXTTEMPLATOR_POSITION_H_
#define _TEXTTEMPLATOR_POSITION_H_


#include <cstddef>

#include "texttemplator/Alias.h"
#include "texttemplator/lexer/Token.h"


struct Position {
public:
    std::size_t m_column;
    std::size_t m_line;

    Position(): m_column(1), m_line(1) {}
    Position(std::size_t column, std::size_t line): m_column(column), m_line(line) {}
    Position(const Position& position): m_column(position.m_column), m_line(position.m_line) {}
    const Position& operator=(const Position& position) { 
        m_column = position.m_column; 
        m_line = position.m_line;
        return *this;
    }

    bool operator==(const Position& position) const { 
        return m_column == position.m_column && m_line == position.m_line;
    }

    static Position from_token(const Token& token) {
        return Position(token.start_column(), token.line());
    }
};

#endif // !_TEXTTEMPLATOR_POSITION_H_
