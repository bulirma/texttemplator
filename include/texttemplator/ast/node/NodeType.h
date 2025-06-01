#ifndef _TEXTTEMPLATOR_NODE_TYPE_H_
#define _TEXTTEMPLATOR_NODE_TYPE_H_


#include <array>
#include <cstddef>
#include <string_view>


enum class NodeType {
    CONTAINER, TEXT,

    FOR, BREAK, CONTINUE, IF,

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

constexpr std::array<std::string_view, static_cast<std::size_t>(NodeType::NIL) + 1> NodeTypeRepr = {
    "container",
    "text",
    "for",
    "break",
    "continue",
    "if",
    "expr",
    "assign",
    "sum",
    "subt",
    "mult",
    "div",
    "intdiv",
    "mod",
    "eq",
    "neq",
    "lt",
    "gt",
    "leq",
    "geq",
    "and",
    "or",
    "not",
    "match",
    "not_match",
    "index",
    "range",
    "length",
    "var",
    "int",
    "float",
    "bool",
    "str",
    "nil",
};

constexpr char ELSE_SUBNODE_REPR[] = "else";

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

inline bool is_expr_node(NodeType type) {
    switch (type) {
        case NodeType::TEXT:
        case NodeType::CONTAINER:
        case NodeType::IF:
        case NodeType::FOR:
        case NodeType::BREAK:
        case NodeType::CONTINUE:
            return false;
        default:
            return true;
    }
}


#endif // !_TEXTTEMPLATOR_NODE_TYPE_H_
