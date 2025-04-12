#include "texttemplator/ast/node/AssignmentNode.h"

#include "texttemplator/ast/node/Node.h"


bool AssignmentNode::is_intifiable() const {
    return false;
}

bool AssignmentNode::is_floatifiable() const {
    return false;
}

bool AssignmentNode::is_boolifiable() const {
    return false;
}

bool AssignmentNode::is_stringifiable() const {
    return false;
}

bool AssignmentNode::get_int() const {
    return false;
}

bool AssignmentNode::get_float() const {
    return false;
}

bool AssignmentNode::get_bool() const {
    return false;
}

bool AssignmentNode::get_str() const {
    return false;
}

NodeType AssignmentNode::type() const {
    return NodeType::SUM;
}
