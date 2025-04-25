#include "texttemplator/ast/node/ContainerNode.h"


ContainerNode::ContainerNode(logger_ptr_t logger, Position position): Node(logger, position), m_body() {}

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
