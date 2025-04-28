#ifndef _TEXTTEMPLATOR_NODE_TYPE_H_
#define _TEXTTEMPLATOR_NODE_TYPE_H_


#include "texttemplator/lexer/TokenTextRepr.h"
#include <type_traits>
enum class NodeType {
    CONTAINER, TEXT,

    FOR, IF,

    EXPR,
    ASSIGN,
    SUM, SUBT, MULT, DIV, INTDIV, MOD,
    EQ, NEQ,
    LT, GT, LEQ, GEQ,
    AND, OR, NOT,
    MATCH, NOT_MATCH,

    INDEX, RANGE, LENGTH,
    
    VAR,
    INT, FLOAT, BOOL, STR, NIL
};


consteval bool is_bool_bin_op_type(NodeType type) {
    switch (type) {
        case NodeType::EQ:
        case NodeType::NEQ:
        case NodeType::LT:
        case NodeType::LEQ:
        case NodeType::GT:
        case NodeType::GEQ:
        case NodeType::AND:
        case NodeType::OR:
        case NodeType::MATCH:
        case NodeType::NOT_MATCH:
            return true;
        default:
            return false;
    }
}


#endif // !_TEXTTEMPLATOR_NODE_TYPE_H_
