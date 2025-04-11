#include "texttemplator/ast/node/GreaterThanNode.h"

#include "texttemplator/ast/node/Node.h"


bool GreaterThanNode::is_intifiable() const {
    return false;
}

bool GreaterThanNode::is_floatifiable() const {
    return false;
}

bool GreaterThanNode::is_boolifiable() const {
    return false;
}

bool GreaterThanNode::is_stringifiable() const {
    return false;
}

bool GreaterThanNode::get_int() const {
    return false;
}

bool GreaterThanNode::get_float() const {
    return false;
}

bool GreaterThanNode::get_bool() const {
    return false;
}

bool GreaterThanNode::get_str() const {
    return false;
}

NodeType GreaterThanNode::type() const {
    return NodeType::GT;
}
