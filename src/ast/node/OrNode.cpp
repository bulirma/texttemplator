#include "texttemplator/ast/node/OrNode.h"

#include "texttemplator/ast/node/Node.h"


bool OrNode::is_intifiable() const {
    return false;
}

bool OrNode::is_floatifiable() const {
    return false;
}

bool OrNode::is_boolifiable() const {
    return false;
}

bool OrNode::is_stringifiable() const {
    return false;
}

bool OrNode::get_int() const {
    return false;
}

bool OrNode::get_float() const {
    return false;
}

bool OrNode::get_bool() const {
    return false;
}

bool OrNode::get_str() const {
    return false;
}

NodeType OrNode::type() const {
    return NodeType::OR;
}
