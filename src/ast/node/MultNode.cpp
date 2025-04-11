#include "texttemplator/ast/node/MultNode.h"

#include "texttemplator/ast/node/Node.h"


bool MultNode::is_intifiable() const {
    return false;
}

bool MultNode::is_floatifiable() const {
    return false;
}

bool MultNode::is_boolifiable() const {
    return false;
}

bool MultNode::is_stringifiable() const {
    return false;
}

bool MultNode::get_int() const {
    return false;
}

bool MultNode::get_float() const {
    return false;
}

bool MultNode::get_bool() const {
    return false;
}

bool MultNode::get_str() const {
    return false;
}

NodeType MultNode::type() const {
    return NodeType::MULT;
}
