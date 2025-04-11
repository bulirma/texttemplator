#include "texttemplator/ast/node/IntDivNode.h"

#include "texttemplator/ast/node/Node.h"


bool IntDivNode::is_intifiable() const {
    return false;
}

bool IntDivNode::is_floatifiable() const {
    return false;
}

bool IntDivNode::is_boolifiable() const {
    return false;
}

bool IntDivNode::is_stringifiable() const {
    return false;
}

bool IntDivNode::get_int() const {
    return false;
}

bool IntDivNode::get_float() const {
    return false;
}

bool IntDivNode::get_bool() const {
    return false;
}

bool IntDivNode::get_str() const {
    return false;
}

NodeType IntDivNode::type() const {
    return NodeType::INTDIV;
}
