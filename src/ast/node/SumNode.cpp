#include "texttemplator/ast/node/SumNode.h"

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/BinOpExprNode.h"
#include "texttemplator/ast/node/IndexNode.h"
#include "texttemplator/ast/node/NodeType.h"
#include "texttemplator/variable/Variable.h"


SumNode::SumNode(logger_ptr_t logger, Position position): BinOpExprNode(logger, position) {}

SumNode::SumNode(logger_ptr_t logger,
                 Position position,
                 std::unique_ptr<ExprNode>&& left,
                 std::unique_ptr<ExprNode>&& right):
    BinOpExprNode(logger, position, std::move(left), std::move(right)) {}

bool SumNode::get_int(i64_t& number) const {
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
        number = left + right;
        return true;
    }
    return false;
}

bool SumNode::get_float(dbl_t& number) const {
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
        number = left + right;
        return true;
    }
    return false;
}

bool SumNode::get_str(str_t& text) const {
    if (m_left->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_left.get())->init();
    }
    if (m_right->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_right.get())->init();
    }
    str_t left, right;
    bool la = m_left->get_str(left);
    bool ra = m_right->get_str(right);
    if (la && ra) {
        text = left + right;
        return true;
    }
    return false;
}

VarType SumNode::value_type() const {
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
    } else if (left_type == VarType::STRING && right_type == VarType::STRING) {
        return VarType::STRING;
    }
    throw RuntimeException::type_error_invalid_expression(m_position);
}

NodeType SumNode::type() const {
    return NodeType::SUM;
}
