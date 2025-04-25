#ifndef _TEXTTEMPLATOR_NODE_H_
#define _TEXTTEMPLATOR_NODE_H_


#include "texttemplator/Alias.h"
#include "texttemplator/Position.h"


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


class Node {
protected:
    logger_ptr_t m_logger;
    Position m_position;

public:
    Node(logger_ptr_t logger, Position position): m_logger(logger), m_position(position) {}
    virtual ~Node() {}

    virtual NodeType type() const = 0;
    virtual void eval(str_t& output) = 0;
};


#endif // !_TEXTTEMPLATOR_NODE_H_
