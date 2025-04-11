#include "texttemplator/ast/node/FloatNode.h"

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/Node.h"


FloatNode::FloatNode(dbl_t value): m_value(value) {}

bool FloatNode::is_intifiable() const {
    return false;
}

bool FloatNode::is_floatifiable() const {
    return false;
}

bool FloatNode::is_boolifiable() const {
    return false;
}

bool FloatNode::is_stringifiable() const {
    return false;
}

bool FloatNode::get_int() const {
    return false;
}

bool FloatNode::get_float() const {
    return false;
}

bool FloatNode::get_bool() const {
    return false;
}

bool FloatNode::get_str() const {
    return false;
}

NodeType FloatNode::type() const {
    return NodeType::FLOAT;
}

