#include "texttemplator/ast/node/LengthNode.h"


LengthNode::LengthNode(std::unique_ptr<ExprNode>&& operand): m_operand(std::move(operand)) {}

bool LengthNode::is_intifiable() const {
    return false;
}

bool LengthNode::is_floatifiable() const {
    return false;
}

bool LengthNode::is_boolifiable() const {
    return false;
}

bool LengthNode::is_stringifiable() const {
    return false;
}

bool LengthNode::get_int() const {
    return false;
}

bool LengthNode::get_float() const {
    return false;
}

bool LengthNode::get_bool() const {
    return false;
}

bool LengthNode::get_str() const {
    return false;
}

NodeType LengthNode::type() const {
    return NodeType::LENGTH;
}
