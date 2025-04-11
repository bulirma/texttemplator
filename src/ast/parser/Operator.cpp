#include "texttemplator/ast/parser/Operator.h"

#include "texttemplator/lexer/TokenType.h"


bool is_literal(TokenType token_type) {
    switch (token_type) {
        case TokenType::INT_LIT:
        case TokenType::FLOAT_LIT:
        case TokenType::BOOL_LIT:
        case TokenType::STRING_LIT:
        case TokenType::NIL:
            return true;
        default:
            return false;
    }
}

bool is_operator(TokenType token_type) {
    switch (token_type) {
        case TokenType::SUM_OP:
        case TokenType::SUBT_OP:
        case TokenType::MULT_OP:
        case TokenType::DIV_OP:
        case TokenType::INT_DIV_OP:
        case TokenType::MODULO_OP:
        case TokenType::EQ_OP:
        case TokenType::NEQ_OP:
        case TokenType::LT_OP:
        case TokenType::GT_OP:
        case TokenType::LEQ_OP:
        case TokenType::GEQ_OP:
        case TokenType::MATCH_OP:
            return true;
        default:
            return false;
    }
}
