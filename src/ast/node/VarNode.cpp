#include "texttemplator/ast/node/VarNode.h"


VarNode::VarNode(Variable* varibale_ptr): m_varibale_ptr(varibale_ptr) {}

bool VarNode::is_intifiable() const {
    return false;
}

bool VarNode::is_floatifiable() const {
    return false;
}

bool VarNode::is_boolifiable() const {
    return false;
}

bool VarNode::is_stringifiable() const {
    return false;
}

bool VarNode::get_int() const {
    return false;
}

bool VarNode::get_float() const {
    return false;
}

bool VarNode::get_bool() const {
    return false;
}

bool VarNode::get_str() const {
    return false;
}

NodeType VarNode::type() const {
    return NodeType::VAR;
}
