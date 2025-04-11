#include "texttemplator/ast/node/DivNode.h"

#include "texttemplator/ast/node/Node.h"


bool DivNode::is_intifiable() const {
    return false;
}

bool DivNode::is_floatifiable() const {
    return false;
}

bool DivNode::is_boolifiable() const {
    return false;
}

bool DivNode::is_stringifiable() const {
    return false;
}

bool DivNode::get_int() const {
    return false;
}

bool DivNode::get_float() const {
    return false;
}

bool DivNode::get_bool() const {
    return false;
}

bool DivNode::get_str() const {
    return false;
}

NodeType DivNode::type() const {
    return NodeType::DIV;
}

