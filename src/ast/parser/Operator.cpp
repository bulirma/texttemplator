#include "texttemplator/ast/parser/Operator.h"

#include "texttemplator/lexer/TokenType.h"
#include <stdexcept>


bool is_literal(TokenType token_type) {
    switch (token_type) {
        case TokenType::INT_LIT:
        case TokenType::FLOAT_LIT:
        case TokenType::FLOAT_NAN:
        case TokenType::FLOAT_INF:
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
        case TokenType::NOT_MATCH_OP:
        case TokenType::ASSIGNMENT_OP:
            return true;
        default:
            return false;
    }
}

BinOperator translate_operator(TokenType token_type) {
    switch (token_type) {
        case TokenType::SUM_OP:
            return BinOperator::SUM;
        case TokenType::SUBT_OP:
            return BinOperator::SUBTRACTION;
        case TokenType::MULT_OP:
            return BinOperator::MULTIPLICATION;
        case TokenType::DIV_OP:
            return BinOperator::DIVISION;
        case TokenType::INT_DIV_OP:
            return BinOperator::INT_DIVISION;
        case TokenType::MODULO_OP:
            return BinOperator::MODULO;
        case TokenType::EQ_OP:
            return BinOperator::EQUALITY;
        case TokenType::NEQ_OP:
            return BinOperator::INEQUALITY;
        case TokenType::LT_OP:
            return BinOperator::LT;
        case TokenType::GT_OP:
            return BinOperator::GT;
        case TokenType::LEQ_OP:
            return BinOperator::LEQ;
        case TokenType::GEQ_OP:
            return BinOperator::GEQ;
        case TokenType::MATCH_OP:
            return BinOperator::MATCH;
        case TokenType::NOT_MATCH_OP:
            return BinOperator::NOT_MATCH;
        case TokenType::ASSIGNMENT_OP:
            return BinOperator::ASSIGNMENT;
        default:
            return BinOperator::UNDEFINED;
    }
}

OperationPriority operator_priority(BinOperator op) {
    switch (op) {
        case BinOperator::SUM:
        case BinOperator::SUBTRACTION:
            return OperationPriority::ADDITION;

        case BinOperator::MULTIPLICATION:
        case BinOperator::DIVISION:
        case BinOperator::INT_DIVISION:
        case BinOperator::MODULO:
            return OperationPriority::MULTIPLICATION;

        case BinOperator::AND:
        case BinOperator::OR:
            return OperationPriority::CONDITIONING;

        case BinOperator::EQUALITY:
        case BinOperator::INEQUALITY:
        case BinOperator::LT:
        case BinOperator::GT:
        case BinOperator::LEQ:
        case BinOperator::GEQ:
        case BinOperator::MATCH:
        case BinOperator::NOT_MATCH:
            return OperationPriority::COMPARISON;

        case BinOperator::ASSIGNMENT:
            return OperationPriority::ASSIGNMENT;
        default:
            throw std::logic_error("priority not defined for given operator - shouldn't be needed");
            break;
    }
}

bool is_operation_operator(BinOperator op) {
    switch (op) {
        case BinOperator::UNDEFINED:
        case BinOperator::OPEN_PARENTHESIS:
        case BinOperator::CLOSE_PARENTHESIS:
            return false;
        default:
            return true;
    }
}

bool accepts_nil(BinOperator op) {
    switch (op) {
        case BinOperator::EQUALITY:
        case BinOperator::INEQUALITY:
        case BinOperator::ASSIGNMENT:
            return true;
        default:
            return false;
    }
}

bool right_lower_piority(BinOperator left, BinOperator right) {
    if (left == BinOperator::ASSIGNMENT && right == BinOperator::ASSIGNMENT) {
        return false;
    }
    OperationPriority left_priority = operator_priority(left);
    OperationPriority right_priority = operator_priority(right);
    bool right_is_not_division = right != BinOperator::DIVISION
                              && right != BinOperator::INT_DIVISION
                              && right != BinOperator::MODULO;
    bool are_associative = left_priority == right_priority && right_is_not_division;
    return left_priority > right_priority || are_associative;
}
