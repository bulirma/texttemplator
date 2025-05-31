#include "texttemplator/ast/node/MultNode.h"

#include "texttemplator/Alias.h"
#include "texttemplator/Util.h"
#include "texttemplator/ast/node/IndexNode.h"
#include "texttemplator/variable/Variable.h"


MultNode::MultNode(logger_ptr_t logger, Position position): BinOpExprNode(logger, position) {}

MultNode::MultNode(logger_ptr_t logger,
                   Position position,
                   std::unique_ptr<ExprNode>&& left,
                   std::unique_ptr<ExprNode>&& right):
        BinOpExprNode(logger, position, std::move(left), std::move(right)) {}

bool MultNode::get_int(i64_t& number) const {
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
        number = left * right;
        return true;
    }
    return false;
}

bool MultNode::get_float(dbl_t& number) const {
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
        number = left * right;
        return true;
    }
    return false;
}

bool MultNode::get_str(str_t& text) const {
    if (m_left->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_left.get())->init();
    }
    if (m_right->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_right.get())->init();
    }
    str_t t;
    i64_t n;
    if (m_left->get_str(t) && m_right->get_int(n)) {
        text = multiply_string(t, n);
        return true;
    }
    if (m_left->get_int(n) && m_right->get_str(t)) {
        text = multiply_string(t, n);
        return true;
    }
    return false;
}

VarType MultNode::value_type() const {
    VarType left_type = m_left->value_type();
    VarType right_type = m_right->value_type();
    if (left_type == VarType::INT) {
        if (right_type == VarType::INT) {
            return VarType::INT;
        }
        if (right_type == VarType::FLOAT) {
            return VarType::FLOAT;
        }
        if (right_type == VarType::STRING) {
            return VarType::STRING;
        }
    } else if (left_type == VarType::FLOAT) {
        if (right_type == VarType::INT || right_type == VarType::FLOAT) {
            return VarType::FLOAT;
        }
    } else if (left_type == VarType::STRING && right_type == VarType::INT) {
        return VarType::STRING;
    }
    throw RuntimeException::type_error_invalid_expression(m_position);
}

NodeType MultNode::type() const {
    return NodeType::MULT;
}
