#include "texttemplator/ast/node/IfNode.h"

#include "texttemplator/ast/node/ContainerNode.h"


IfNode::IfNode(logger_ptr_t logger, Position position, std::unique_ptr<ExprNode>&& condition):
    ContainerNode(logger, position), m_condition(std::move(condition)), m_else(nullptr) {}

IfNode::IfNode(logger_ptr_t logger, Position position,
               std::unique_ptr<ExprNode>&& condition,
               std::unique_ptr<ContainerNode>&& else_node): 
    ContainerNode(logger, position), m_condition(std::move(condition)), m_else(std::move(else_node)) {}

bool IfNode::equal_tree(const Node& other) const {
    if (ContainerNode::equal_tree(other)) { return false; }
    const IfNode& o = dynamic_cast<const IfNode&>(other);
    if (!m_condition->equal_tree(*o.m_condition)) { return false; }
    if (m_else == nullptr) {
        return o.m_else == nullptr;
    }
    return m_else->equal_tree(*(o.m_else));
}

NodeType IfNode::type() const {
    return NodeType::IF;
}

void IfNode::eval(str_t& output) {
    bool condition;
    bool ca = m_condition->get_bool(condition);
    if (!ca) {
        // TODO: error
    }
    if (condition) {
        for (auto&& it = m_body.begin(); it != m_body.end(); ++it) {
            str_t node_output;
            it->get()->eval(node_output);
            output += node_output;
        }
    }
    if (m_else == nullptr) {
        return;
    }
    m_else->eval(output);
}
