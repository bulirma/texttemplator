#include "texttemplator/ast/node/ContainerNode.h"


ContainerNode::ContainerNode(logger_ptr_t logger, Position position): Node(logger, position), m_body() {}

bool ContainerNode::equal_tree(const Node& other) const {
    if (type() != other.type()) { return false; }
    const ContainerNode& o = dynamic_cast<const ContainerNode&>(other);
    if (m_position != o.m_position) { return false; }
    if (m_body.size() != o.m_body.size()) { return false; }
    for (ts_t i = 0; i < m_body.size(); ++i) {
        const Node& child = *(m_body[i]);
        const Node& other_child = *(o.m_body[i]);
        if (!child.equal_tree(other_child)) { return false; }
    }
    return true;
}

NodeType ContainerNode::type() const {
    return NodeType::CONTAINER;
}

void ContainerNode::eval(str_t& output) {
    for (auto&& it = m_body.begin(); it != m_body.end(); ++it) {
        str_t node_output;
        it->get()->eval(node_output);
        output += node_output;
    }
}
