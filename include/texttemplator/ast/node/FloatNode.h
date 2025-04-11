#ifndef _TEXTTEMPLATOR_FLOAT_NODE_H_
#define _TEXTTEMPLATOR_FLOAT_NODE_h_


#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/ExprNode.h"


class FloatNode: public ExprNode {
private:
    dbl_t m_value;

public:
    FloatNode(dbl_t value);

    bool is_intifiable() const override;
    bool is_floatifiable() const override;
    bool is_boolifiable() const override;
    bool is_stringifiable() const override;
    bool get_int() const override;
    bool get_float() const override;
    bool get_bool() const override;
    bool get_str() const override;

    NodeType type() const override;
};


#endif // !_TEXTTEMPLATOR_FLOAT_NODE_h_
