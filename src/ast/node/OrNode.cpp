#include "texttemplator/ast/node/OrNode.h"

#include "texttemplator/ast/node/Node.h"


OrNode::OrNode(logger_ptr_t logger, Position position): BinOpExprNode(logger, position) {}

//bool OrNode::is_intifiable() const {
//    return false;
//}
//
//bool OrNode::is_floatifiable() const {
//    return false;
//}
//
//bool OrNode::is_boolifiable() const {
//    return false;
//}
//
//bool OrNode::is_stringifiable() const {
//    return false;
//}

bool OrNode::get_bool(bool& value) const {
    bool left, right;
    bool la = m_left->get_bool(left);
    bool ra = m_left->get_bool(right);
    if (la && ra) {
        value = left || right;
        return true;
    }
    return false;
}

void OrNode::infer_type() {
    VarType left_type = m_left->m_inferred_type;
    VarType right_type = m_right->m_inferred_type;
    if (left_type == VarType::BOOL && right_type == VarType::BOOL) {
        m_inferred_type = VarType::BOOL;
    }
}

NodeType OrNode::type() const {
    return NodeType::OR;
}

void OrNode::eval(str_t& output) {
}
