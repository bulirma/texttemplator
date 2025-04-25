#include "texttemplator/ast/node/IfNode.h"
#include "texttemplator/ast/node/ContainerNode.h"


IfNode::IfNode(logger_ptr_t logger, Position position, std::unique_ptr<ExprNode>&& condition):
    ContainerNode(logger, position), m_condition(std::move(condition)), m_else(nullptr) {}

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
