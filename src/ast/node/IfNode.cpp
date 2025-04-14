#include "texttemplator/ast/node/IfNode.h"
#include "texttemplator/ast/node/ContainerNode.h"


IfNode::IfNode(std::unique_ptr<ExprNode>&& condition):
    ContainerNode(), m_condition(std::move(condition)), m_else(nullptr) {}

NodeType IfNode::type() const {
    return NodeType::IF;
}
