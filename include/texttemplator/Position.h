#ifndef _TEXTTEMPLATOR_POSITION_H_
#define _TEXTTEMPLATOR_POSITION_H_


#include <cstddef>

#include "texttemplator/Alias.h"
#include "texttemplator/lexer/Token.h"


struct Position {
public:
    std::size_t m_column;
    std::size_t m_line;

    Position() {}
    Position(std::size_t column, std::size_t line): m_column(column), m_line(line) {}
    Position(const Position& position): m_column(position.m_column), m_line(position.m_line) {}

    static Position from_token(const Token& token) {
        return Position(token.start_column(), token.line());
    }
};

#endif // !_TEXTTEMPLATOR_POSITION_H_
