#include "texttemplator/ast/node/AndNode.h"

#include "texttemplator/ast/node/Node.h"


bool AndNode::is_intifiable() const {
    return false;
}

bool AndNode::is_floatifiable() const {
    return false;
}

bool AndNode::is_boolifiable() const {
    return false;
}

bool AndNode::is_stringifiable() const {
    return false;
}

bool AndNode::get_int() const {
    return false;
}

bool AndNode::get_float() const {
    return false;
}

bool AndNode::get_bool() const {
    return false;
}

bool AndNode::get_str() const {
    return false;
}

NodeType AndNode::type() const {
    return NodeType::AND;
}
