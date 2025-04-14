#ifndef _TEXTTEMPLATOR_IF_NODE_H_
#define _TEXTTEMPLATOR_IF_NODE_H_


#include <memory>

#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/ContainerNode.h"


class IfNode: public ContainerNode {
    friend class Parser;
    using ContainerNode::ContainerNode;

private:
    std::unique_ptr<ExprNode> m_condition;
    std::unique_ptr<ContainerNode> m_else;

public:
    IfNode(std::unique_ptr<ExprNode>&& condition);

    NodeType type() const override;
};


#endif // !_TEXTTEMPLATOR_IF_NODE_H_
