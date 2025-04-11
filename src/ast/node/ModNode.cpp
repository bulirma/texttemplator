#include "texttemplator/ast/node/ModNode.h"

#include "texttemplator/ast/node/Node.h"


bool ModNode::is_intifiable() const {
    return false;
}

bool ModNode::is_floatifiable() const {
    return false;
}

bool ModNode::is_boolifiable() const {
    return false;
}

bool ModNode::is_stringifiable() const {
    return false;
}

bool ModNode::get_int() const {
    return false;
}

bool ModNode::get_float() const {
    return false;
}

bool ModNode::get_bool() const {
    return false;
}

bool ModNode::get_str() const {
    return false;
}

NodeType ModNode::type() const {
    return NodeType::MOD;
}
