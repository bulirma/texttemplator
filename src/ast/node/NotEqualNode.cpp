#include "texttemplator/ast/node/NotEqualNode.h"

#include "texttemplator/ast/node/Node.h"


bool NotEqualNode::is_intifiable() const {
    return false;
}

bool NotEqualNode::is_floatifiable() const {
    return false;
}

bool NotEqualNode::is_boolifiable() const {
    return false;
}

bool NotEqualNode::is_stringifiable() const {
    return false;
}

bool NotEqualNode::get_int() const {
    return false;
}

bool NotEqualNode::get_float() const {
    return false;
}

bool NotEqualNode::get_bool() const {
    return false;
}

bool NotEqualNode::get_str() const {
    return false;
}

NodeType NotEqualNode::type() const {
    return NodeType::NEQ;
}
