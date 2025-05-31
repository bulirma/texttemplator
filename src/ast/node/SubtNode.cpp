#include "texttemplator/ast/node/SubtNode.h"
#include "texttemplator/ast/node/BinOpExprNode.h"
#include "texttemplator/ast/node/IndexNode.h"


SubtNode::SubtNode(logger_ptr_t logger, Position position): BinOpExprNode(logger, position) {}

SubtNode::SubtNode(logger_ptr_t logger,
                   Position position,
                   std::unique_ptr<ExprNode>&& left,
                   std::unique_ptr<ExprNode>&& right):
    BinOpExprNode(logger, position, std::move(left), std::move(right)) {}

bool SubtNode::get_int(i64_t& number) const {
    if (m_left->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_left.get())->init();
    }
    if (m_right->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_right.get())->init();
    }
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
    if (m_left->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_left.get())->init();
    }
    if (m_right->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_right.get())->init();
    }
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

VarType SubtNode::value_type() const {
    VarType left_type = m_left->value_type();
    VarType right_type = m_right->value_type();
    if (left_type == VarType::INT) {
        if (right_type == VarType::INT) {
            return VarType::INT;
        }
        if (right_type == VarType::FLOAT) {
            return VarType::FLOAT;
        }
    } else if (left_type == VarType::FLOAT) {
        if (right_type == VarType::INT || right_type == VarType::FLOAT) {
            return VarType::FLOAT;
        }
    }
    throw RuntimeException::type_error_invalid_expression(m_position);
}

NodeType SubtNode::type() const {
    return NodeType::SUBT;
}
