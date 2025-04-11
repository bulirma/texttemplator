#include "texttemplator/ast/node/StrNode.h"

#include "texttemplator/ast/node/Node.h"


StrNode::StrNode(const str_t& value): m_value(value) {}

bool StrNode::is_intifiable() const {
    return false;
}

bool StrNode::is_floatifiable() const {
    return false;
}

bool StrNode::is_boolifiable() const {
    return false;
}

bool StrNode::is_stringifiable() const {
    return false;
}

bool StrNode::get_int() const {
    return false;
}

bool StrNode::get_float() const {
    return false;
}

bool StrNode::get_bool() const {
    return false;
}

bool StrNode::get_str() const {
    return false;
}

NodeType StrNode::type() const {
    return NodeType::STR;
}
