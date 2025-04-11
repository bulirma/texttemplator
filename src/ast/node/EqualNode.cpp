#include "texttemplator/ast/node/EqualNode.h"

#include "texttemplator/ast/node/Node.h"


bool EqualNode::is_intifiable() const {
    return false;
}

bool EqualNode::is_floatifiable() const {
    return false;
}

bool EqualNode::is_boolifiable() const {
    return false;
}

bool EqualNode::is_stringifiable() const {
    return false;
}

bool EqualNode::get_int() const {
    return false;
}

bool EqualNode::get_float() const {
    return false;
}

bool EqualNode::get_bool() const {
    return false;
}

bool EqualNode::get_str() const {
    return false;
}

NodeType EqualNode::type() const {
    return NodeType::EQ;
}
