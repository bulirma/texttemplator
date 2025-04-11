#include "texttemplator/ast/node/GreaterEqualNode.h"

#include "texttemplator/ast/node/Node.h"


bool GreaterEqualNode::is_intifiable() const {
    return false;
}

bool GreaterEqualNode::is_floatifiable() const {
    return false;
}

bool GreaterEqualNode::is_boolifiable() const {
    return false;
}

bool GreaterEqualNode::is_stringifiable() const {
    return false;
}

bool GreaterEqualNode::get_int() const {
    return false;
}

bool GreaterEqualNode::get_float() const {
    return false;
}

bool GreaterEqualNode::get_bool() const {
    return false;
}

bool GreaterEqualNode::get_str() const {
    return false;
}

NodeType GreaterEqualNode::type() const {
    return NodeType::GEQ;
}
