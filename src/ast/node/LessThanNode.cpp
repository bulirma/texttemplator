#include "texttemplator/ast/node/LessThanNode.h"

#include "texttemplator/ast/node/Node.h"


bool LessThanNode::is_intifiable() const {
    return false;
}

bool LessThanNode::is_floatifiable() const {
    return false;
}

bool LessThanNode::is_boolifiable() const {
    return false;
}

bool LessThanNode::is_stringifiable() const {
    return false;
}

bool LessThanNode::get_int() const {
    return false;
}

bool LessThanNode::get_float() const {
    return false;
}

bool LessThanNode::get_bool() const {
    return false;
}

bool LessThanNode::get_str() const {
    return false;
}

NodeType LessThanNode::type() const {
    return NodeType::LT;
}
