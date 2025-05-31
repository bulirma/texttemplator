#ifndef _TEXTTEMPLATOR_NOT_NODE_H_
#define _TEXTTEMPLATOR_NOT_NODE_H_


#include <memory>

#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/UnOpExprNode.h"


class NotNode: public UnOpExprNode {
private:
    std::unique_ptr<ExprNode> m_operand;

public:
    NotNode(logger_ptr_t logger, Position position, std::unique_ptr<ExprNode>&& operand);

    bool get_bool(bool& value) const override;

    VarType value_type() const override;

    NodeType type() const override;
};


#endif // !_TEXTTEMPLATOR_NOT_NODE_H_
