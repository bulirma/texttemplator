#include "texttemplator/ast/node/SumNode.h"

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/BinOpExprNode.h"
#include "texttemplator/ast/node/Node.h"
#include "texttemplator/exception/Message.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/variable/Variable.h"


SumNode::SumNode(logger_ptr_t logger, Position position): BinOpExprNode(logger, position) {}

SumNode::SumNode(logger_ptr_t logger,
                 Position position,
                 std::unique_ptr<ExprNode>&& left,
                 std::unique_ptr<ExprNode>&& right):
    BinOpExprNode(logger, position, std::move(left), std::move(right)) {}

//bool SumNode::is_intifiable() const {
//    if (m_left->is_intifiable() && m_right->is_intifiable()) {
//        return true;
//    }
//    if (m_left->is_floatifiable() && m_right->is_floatifiable()) {
//        return true;
//    }
//    return false;
//}
//
//bool SumNode::is_floatifiable() const {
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
//bool SumNode::is_boolifiable() const {
//    return false;
//}

bool SumNode::get_int(i64_t& number) const {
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
    str_t left, right;
    bool la = m_left->get_str(left);
    bool ra = m_right->get_str(right);
    if (la && ra) {
        text = left + right;
        return true;
    }
    return false;
}

void SumNode::infer_type() {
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
        return;
    }
    if (left_type == VarType::STRING && right_type == VarType::STRING) {
        m_inferred_type = VarType::STRING;
    }
}

//VarType SumNode::expr_type() const {
//    return VarType::INT;
//}

NodeType SumNode::type() const {
    return NodeType::SUM;
}
