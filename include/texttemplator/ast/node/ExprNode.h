#ifndef _TEXTTEMPLATOR_EXPR_NODE_H_
#define _TEXTTEMPLATOR_EXPR_NODE_H_


#include "texttemplator/ast/node/Node.h"


class ExprNode: Node {
public:
    virtual bool is_intifiable() const = 0;
    virtual bool is_floatifiable() const = 0;
    virtual bool is_boolifiable() const = 0;
    virtual bool is_stringifiable() const = 0;
    virtual bool get_int() const = 0;
    virtual bool get_float() const = 0;
    virtual bool get_bool() const = 0;
    virtual bool get_str() const = 0;
};


#endif // !_TEXTTEMPLATOR_EXPR_NODE_H_
