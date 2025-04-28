#include "texttemplator/ast/node/GreaterEqualNode.h"

#include "texttemplator/ast/node/Node.h"


GreaterEqualNode::GreaterEqualNode(logger_ptr_t logger, Position position): BinOpExprNode(logger, position) {}

GreaterEqualNode::GreaterEqualNode(logger_ptr_t logger,
                                   Position position,
                                   std::unique_ptr<ExprNode>&& left,
                                   std::unique_ptr<ExprNode>&& right):
    BinOpExprNode(logger, position, std::move(left), std::move(right)) {}

//bool GreaterEqualNode::is_intifiable() const {
//    return false;
//}
//
//bool GreaterEqualNode::is_floatifiable() const {
//    return false;
//}
//
//bool GreaterEqualNode::is_boolifiable() const {
//    return false;
//}
//
//bool GreaterEqualNode::is_stringifiable() const {
//    return false;
//}

bool GreaterEqualNode::get_bool(bool& value) const {
    if (m_left->inferred_type() == VarType::STRING) {
        str_t ls, rs;
        bool la = m_left->get_str(ls);
        bool ra = m_left->get_str(rs);
        if (la && ra) {
            value = ls >= rs;
            return true;
        }
        return false;
    }
    dbl_t lf, rf;
    bool la = m_left->get_float(lf);
    bool ra = m_left->get_float(rf);
    if (la && ra) {
        value = lf >= rf;
        return true;
    }
    return false;
}

void GreaterEqualNode::infer_type() {
    VarType left_type = m_left->inferred_type();
    VarType right_type = m_right->inferred_type();
    if (left_type == VarType::STRING && right_type == VarType::STRING) {
        m_inferred_type = VarType::BOOL;
        return;
    }
    if (left_type == VarType::INT || left_type == VarType::FLOAT) {
        if (right_type == VarType::INT || right_type == VarType::FLOAT) {
            m_inferred_type = VarType::BOOL;
        }
    }
}

NodeType GreaterEqualNode::type() const {
    return NodeType::GEQ;
}
