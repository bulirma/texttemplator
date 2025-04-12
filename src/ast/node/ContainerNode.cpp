#include "texttemplator/ast/node/ContainerNode.h"


ContainerNode::ContainerNode(): m_body() {}

NodeType ContainerNode::type() const {
    return NodeType::CONTAINER;
}
