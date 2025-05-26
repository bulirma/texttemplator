#include "texttemplator/ast/node/DivNode.h"

#include <cstdlib>
#include <limits>

#include "texttemplator/ast/node/Node.h"
#include "texttemplator/exception/RuntimeException.h"
#include "texttemplator/variable/Variable.h"


DivNode::DivNode(logger_ptr_t logger, Position position): BinOpExprNode(logger, position) {}

DivNode::DivNode(logger_ptr_t logger,
                 Position position,
                 std::unique_ptr<ExprNode>&& left,
                 std::unique_ptr<ExprNode>&& right):
    BinOpExprNode(logger, position, std::move(left), std::move(right)) {}

bool DivNode::get_int([[maybe_unused]]i64_t& number) const {
    return false;
}

bool DivNode::get_float(dbl_t& number) const {
    dbl_t left, right;

    // implicit conversion for int as well
    bool la = m_left->get_float(left);
    bool ra = m_right->get_float(right);

    if (la && ra) {
        if (fabs(right) < std::numeric_limits<dbl_t>::epsilon()) {
            throw RuntimeException::value_error_zero_division(m_position);
        }
        number = left / right;
        return true;
    }
    return false;
}

void DivNode::infer_type() {
    BinOpExprNode::infer_type();
    VarType left_type = m_left->inferred_type();
    VarType right_type = m_right->inferred_type();
    if (left_type == VarType::INT || left_type == VarType::FLOAT) {
        if (right_type == VarType::INT || right_type == VarType::FLOAT) {
            m_inferred_type = VarType::FLOAT;
        }
    }
}

NodeType DivNode::type() const {
    return NodeType::DIV;
}
