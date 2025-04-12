#ifndef _TEXTTEMPLATOR_NODE_H_
#define _TEXTTEMPLATOR_NODE_H_


#include "texttemplator/Alias.h"
#include "texttemplator/lexer/Common.h"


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
    //Position m_position;

public:
    virtual ~Node() {}

    virtual NodeType type() const = 0;
};


#endif // !_TEXTTEMPLATOR_NODE_H_
