#ifndef _TEXTTEMPLATOR_LENGTH_NODE_H_
#define _TEXTTEMPLATOR_LENGTH_NODE_H_


#include <memory>

#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/UnOpExprNode.h"


class LengthNode: public UnOpExprNode {
private:
    std::unique_ptr<ExprNode> m_operand;

public:
    LengthNode(std::unique_ptr<ExprNode>&& operand);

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


#endif // !_TEXTTEMPLATOR_LENGTH_NODE_H_
