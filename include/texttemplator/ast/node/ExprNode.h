#ifndef _TEXTTEMPLATOR_EXPR_NODE_H_
#define _TEXTTEMPLATOR_EXPR_NODE_H_


#include "texttemplator/ast/node/Node.h"


class ExprNode: public Node {
    friend class Parser;
protected:
    bool m_is_silent;

    inline void set_silent(bool silent = true) {
        m_is_silent = silent;
    }

public:
    ExprNode(): m_is_silent(false) {}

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
