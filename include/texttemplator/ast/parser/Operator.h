#ifndef _TEXTTEMPLATOR_OPERATOR_H_
#define _TEXTTEMPLATOR_OPERATOR_H_


#include "texttemplator/lexer/TokenType.h"


enum class OperationPriority {
    ASSIGNMENT,
    COMPARISON,
    ADDITION,
    MULTIPLICATION
};

enum class Operator {
    ASSIGNMENT,

    SUM, SUBTRACTION, MULTIPLICATION, DIVISION, INT_DIVISION, MODULO,

    EQUALITY, INEQUALITY,
    LESS, GREATER, LEQ, GEQ,

    AND, OR, NOT,

    MATCH,

    OPEN_PARENTHESIS, CLOSE_PARENTHESIS
};

bool is_literal(TokenType token_type);
bool is_operator(TokenType token_type);


#endif // !_TEXTTEMPLATOR_OPERATOR_H_
