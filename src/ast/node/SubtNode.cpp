#include "texttemplator/ast/node/SubtNode.h"
#include "texttemplator/ast/node/BinOpExprNode.h"


SubtNode::SubtNode(logger_ptr_t logger, Position position): BinOpExprNode(logger, position) {}

SubtNode::SubtNode(logger_ptr_t logger,
                   Position position,
                   std::unique_ptr<ExprNode>&& left,
                   std::unique_ptr<ExprNode>&& right):
    BinOpExprNode(logger, position, std::move(left), std::move(right)) {}

bool SubtNode::get_int(i64_t& number) const {
    i64_t left, right;
    bool la = m_left->get_int(left);
    bool ra = m_right->get_int(right);
    if (la && ra) {
        number = left - right;
        return true;
    }
    return false;
}

bool SubtNode::get_float(dbl_t& number) const {
    dbl_t left, right;

    // implicit conversion for int as well
    bool la = m_left->get_float(left);
    bool ra = m_right->get_float(right);

    if (la && ra) {
        number = left - right;
        return true;
    }
    return false;
}

void SubtNode::infer_type() {
    BinOpExprNode::infer_type();
    VarType left_type = m_left->inferred_type();
    VarType right_type = m_right->inferred_type();
    if (left_type == VarType::INT) {
        if (right_type == VarType::INT) {
            m_inferred_type = VarType::INT;
            return;
        }
        if (right_type == VarType::FLOAT) {
            m_inferred_type = VarType::FLOAT;
            return;
        }
        return;
    }
    if (left_type == VarType::FLOAT) {
        if (right_type == VarType::INT || right_type == VarType::FLOAT) {
            m_inferred_type = VarType::FLOAT;
        }
    }
}

NodeType SubtNode::type() const {
    return NodeType::SUBT;
}
