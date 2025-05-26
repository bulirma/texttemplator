#include "texttemplator/ast/node/IntDivNode.h"

#include "texttemplator/exception/RuntimeException.h"


IntDivNode::IntDivNode(logger_ptr_t logger, Position position): BinOpExprNode(logger, position) {}

IntDivNode::IntDivNode(logger_ptr_t logger,
                       Position position,
                       std::unique_ptr<ExprNode>&& left,
                       std::unique_ptr<ExprNode>&& right):
    BinOpExprNode(logger, position, std::move(left), std::move(right)) {}

bool IntDivNode::get_int(i64_t& number) const {
    dbl_t left, right;

    // implicit conversion for int as well
    bool la = m_left->get_float(left);
    bool ra = m_right->get_float(right);

    if (la && ra) {
        if (fabs(right) < std::numeric_limits<dbl_t>::epsilon()) {
            throw RuntimeException::value_error_zero_division(m_position);
        }
        number = static_cast<i64_t>(left / right);
        return true;
    }
    return false;
}

void IntDivNode::infer_type() {
    BinOpExprNode::infer_type();
    VarType left_type = m_left->inferred_type();
    VarType right_type = m_right->inferred_type();
    if (left_type == VarType::INT || left_type == VarType::FLOAT) {
        if (right_type == VarType::INT || right_type == VarType::FLOAT) {
            m_inferred_type = VarType::INT;
        }
    }
}

NodeType IntDivNode::type() const {
    return NodeType::INTDIV;
}
