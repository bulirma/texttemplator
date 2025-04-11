#include "texttemplator/ast/node/BoolNode.h"

#include "texttemplator/ast/node/Node.h"


BoolNode::BoolNode(bool value): m_value(value) {}

bool BoolNode::is_intifiable() const {
    return false;
}

bool BoolNode::is_floatifiable() const {
    return false;
}

bool BoolNode::is_boolifiable() const {
    return false;
}

bool BoolNode::is_stringifiable() const {
    return false;
}

bool BoolNode::get_int() const {
    return false;
}

bool BoolNode::get_float() const {
    return false;
}

bool BoolNode::get_bool() const {
    return false;
}

bool BoolNode::get_str() const {
    return false;
}

NodeType BoolNode::type() const {
    return NodeType::BOOL;
}

