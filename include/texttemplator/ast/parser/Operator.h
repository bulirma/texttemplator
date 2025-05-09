#ifndef _TEXTTEMPLATOR_OPERATOR_H_
#define _TEXTTEMPLATOR_OPERATOR_H_


#include "texttemplator/lexer/TokenType.h"


enum class OperationPriority {
    ASSIGNMENT,
    CONDITIONING,
    COMPARISON,
    ADDITION,
    MULTIPLICATION
};

enum class BinOperator {
    ASSIGNMENT,

    SUM, SUBTRACTION, MULTIPLICATION, DIVISION, INT_DIVISION, MODULO,

    EQUALITY, INEQUALITY,
    LT, GT, LEQ, GEQ,

    AND, OR,

    MATCH, NOT_MATCH,

    OPEN_PARENTHESIS, CLOSE_PARENTHESIS,

    UNDEFINED
};

bool is_literal(TokenType token_type);
bool is_operator(TokenType token_type);
BinOperator translate_operator(TokenType token_type);
OperationPriority operator_priority(BinOperator op);
bool is_operation_operator(BinOperator op);
bool accepts_nil(BinOperator op);
bool right_lower_piority(BinOperator left, BinOperator right);


#endif // !_TEXTTEMPLATOR_OPERATOR_H_
