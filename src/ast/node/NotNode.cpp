#include "texttemplator/ast/node/NotNode.h"


NotNode::NotNode(std::unique_ptr<ExprNode>&& operand): m_operand(std::move(operand)) {}

bool NotNode::is_intifiable() const {
    return false;
}

bool NotNode::is_floatifiable() const {
    return false;
}

bool NotNode::is_boolifiable() const {
    return false;
}

bool NotNode::is_stringifiable() const {
    return false;
}

bool NotNode::get_int() const {
    return false;
}

bool NotNode::get_float() const {
    return false;
}

bool NotNode::get_bool() const {
    return false;
}

bool NotNode::get_str() const {
    return false;
}

NodeType NotNode::type() const {
    return NodeType::NOT;
}
