#include "texttemplator/ast/node/MultNode.h"

#include "texttemplator/Alias.h"
#include "texttemplator/Util.h"
#include "texttemplator/ast/node/Node.h"
#include "texttemplator/variable/Variable.h"


MultNode::MultNode(logger_ptr_t logger, Position position): BinOpExprNode(logger, position) {}

MultNode::MultNode(logger_ptr_t logger,
                   Position position,
                   std::unique_ptr<ExprNode>&& left,
                   std::unique_ptr<ExprNode>&& right):
        BinOpExprNode(logger, position, std::move(left), std::move(right)) {}

//bool MultNode::is_intifiable() const {
//    bool left = m_left->is_intifiable() || m_left->is_floatifiable();
//    bool right = m_right->is_intifiable() || m_right->is_floatifiable();
//    return left && right;
//}
//
//bool MultNode::is_floatifiable() const {
//    if (m_left->is_floatifiable()) {
//        if (m_right->is_floatifiable()) {
//            return true;
//        }
//        if (m_right->is_intifiable()) {
//            return true;
//        }
//        return false;
//    }
//    if (m_left->is_intifiable() && m_right->is_floatifiable()) {
//        return true;
//    }
//    return false;
//}
//
//bool MultNode::is_boolifiable() const {
//    return false;
//}
//
//bool MultNode::is_stringifiable() const {
//    if (m_left->is_intifiable() && m_right->is_stringifiable()) {
//        return true;
//    }
//    if (m_left->is_stringifiable() && m_right->is_intifiable()) {
//        return true;
//    }
//    return false;
//}

bool MultNode::get_int(i64_t& number) const {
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

void MultNode::infer_type() {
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
        if (right_type == VarType::STRING) {
            m_inferred_type = VarType::STRING;
            return;
        }
        return;
    }
    if (left_type == VarType::FLOAT) {
        if (right_type == VarType::INT || right_type == VarType::FLOAT) {
            m_inferred_type = VarType::FLOAT;
        }
        return;
    }
    if (left_type == VarType::STRING && right_type == VarType::INT) {
        m_inferred_type = VarType::STRING;
    }
}

NodeType MultNode::type() const {
    return NodeType::MULT;
}
