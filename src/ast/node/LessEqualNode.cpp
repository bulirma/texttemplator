#include "texttemplator/ast/node/LessEqualNode.h"

#include "texttemplator/ast/node/Node.h"


bool LessEqualNode::is_intifiable() const {
    return false;
}

bool LessEqualNode::is_floatifiable() const {
    return false;
}

bool LessEqualNode::is_boolifiable() const {
    return false;
}

bool LessEqualNode::is_stringifiable() const {
    return false;
}

bool LessEqualNode::get_int() const {
    return false;
}

bool LessEqualNode::get_float() const {
    return false;
}

bool LessEqualNode::get_bool() const {
    return false;
}

bool LessEqualNode::get_str() const {
    return false;
}

NodeType LessEqualNode::type() const {
    return NodeType::LEQ;
}
