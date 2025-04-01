#ifndef _TEXTTEMPLATOR_EXPR_NODE_H_
#define _TEXTTEMPLATOR_EXPR_NODE_H_


class ExprNode {
public:
    virtual bool is_intifiable() const = 0;
    virtual bool is_floatifiable() const = 0;
    virtual bool is_boolifiable() const = 0;
    virtual bool is_stringifiable() const = 0;
};


#endif // !_TEXTTEMPLATOR_EXPR_NODE_H_
