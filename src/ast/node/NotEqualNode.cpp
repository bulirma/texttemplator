#include "texttemplator/ast/node/NotEqualNode.h"

#include "texttemplator/ast/node/Node.h"


NotEqualNode::NotEqualNode(logger_ptr_t logger, Position position): BinOpExprNode(logger, position) {}

NotEqualNode::NotEqualNode(logger_ptr_t logger,
                           Position position,
                           std::unique_ptr<ExprNode>&& left,
                           std::unique_ptr<ExprNode>&& right):
    BinOpExprNode(logger, position, std::move(left), std::move(right)) {}

//bool NotEqualNode::is_intifiable() const {
//    return false;
//}
//
//bool NotEqualNode::is_floatifiable() const {
//    return false;
//}
//
//bool NotEqualNode::is_boolifiable() const {
//    return false;
//}
//
//bool NotEqualNode::is_stringifiable() const {
//    return false;
//}

bool NotEqualNode::get_bool(bool& value) const {
    if (m_left->inferred_type() == VarType::BOOL) {
        bool lb, rb;
        bool la = m_left->get_bool(lb);
        bool ra = m_left->get_bool(rb);
        if (la && ra) {
            value = lb != rb;
            return true;
        }
        return false;
    }
    if (m_left->inferred_type() == VarType::STRING) {
        str_t ls, rs;
        bool la = m_left->get_str(ls);
        bool ra = m_left->get_str(rs);
        if (la && ra) {
            value = ls != rs;
            return true;
        }
        return false;
    }
    dbl_t lf, rf;
    bool la = m_left->get_float(lf);
    bool ra = m_left->get_float(rf);
    if (la && ra) {
        value = fabs(lf - rf) >= std::numeric_limits<dbl_t>::epsilon();
        return true;
    }
    return false;
}

void NotEqualNode::infer_type() {
    VarType left_type = m_left->inferred_type();
    VarType right_type = m_right->inferred_type();
    if (left_type == right_type) {
        m_inferred_type = VarType::BOOL;
        return;
    }
    if (left_type == VarType::INT && right_type == VarType::FLOAT) {
        m_inferred_type = VarType::BOOL;
        return;
    }
    if (left_type == VarType::FLOAT && right_type == VarType::INT) {
        m_inferred_type = VarType::BOOL;
    }
}

NodeType NotEqualNode::type() const {
    return NodeType::NEQ;
}

void NotEqualNode::eval(str_t& output) {
}
