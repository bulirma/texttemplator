#include "texttemplator/ast/node/NotMatchNode.h"

#include "texttemplator/ast/node/Node.h"


bool NotMatchNode::is_intifiable() const {
    return false;
}

bool NotMatchNode::is_floatifiable() const {
    return false;
}

bool NotMatchNode::is_boolifiable() const {
    return false;
}

bool NotMatchNode::is_stringifiable() const {
    return false;
}

bool NotMatchNode::get_int() const {
    return false;
}

bool NotMatchNode::get_float() const {
    return false;
}

bool NotMatchNode::get_bool() const {
    return false;
}

bool NotMatchNode::get_str() const {
    return false;
}

NodeType NotMatchNode::type() const {
    return NodeType::NOT_MATCH;
}
