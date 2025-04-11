#include "texttemplator/ast/node/IntNode.h"

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/Node.h"


IntNode::IntNode(i64_t value): m_value(value) {}

bool IntNode::is_intifiable() const {
    return false;
}

bool IntNode::is_floatifiable() const {
    return false;
}

bool IntNode::is_boolifiable() const {
    return false;
}

bool IntNode::is_stringifiable() const {
    return false;
}

bool IntNode::get_int() const {
    return false;
}

bool IntNode::get_float() const {
    return false;
}

bool IntNode::get_bool() const {
    return false;
}

bool IntNode::get_str() const {
    return false;
}

NodeType IntNode::type() const {
    return NodeType::INT;
}
