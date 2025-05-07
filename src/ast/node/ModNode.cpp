#include "texttemplator/ast/node/ModNode.h"

#include "texttemplator/Alias.h"
#include "texttemplator/Util.h"
#include "texttemplator/ast/node/Node.h"


ModNode::ModNode(logger_ptr_t logger, Position position): BinOpExprNode(logger, position) {}

ModNode::ModNode(logger_ptr_t logger,
                 Position position,
                 std::unique_ptr<ExprNode>&& left,
                 std::unique_ptr<ExprNode>&& right):
    BinOpExprNode(logger, position, std::move(left), std::move(right)) {}

//bool ModNode::is_intifiable() const {
//    return false;
//}
//
//bool ModNode::is_floatifiable() const {
//    return false;
//}
//
//bool ModNode::is_boolifiable() const {
//    return false;
//}
//
//bool ModNode::is_stringifiable() const {
//    return false;
//}


bool ModNode::get_int(i64_t& number) const {
    dbl_t left, right;

    // implicit conversion for int as well
    bool la = m_left->get_float(left);
    bool ra = m_right->get_float(right);

    if (la && ra) {
        if (right < std::numeric_limits<dbl_t>::epsilon()) {
            // TODO: handle zero division
        }
        number = static_cast<i64_t>(float_mod(left, right));
        return true;
    }
    return false;
}

void ModNode::infer_type() {
    BinOpExprNode::infer_type();
    VarType left_type = m_left->inferred_type();
    VarType right_type = m_right->inferred_type();
    if (left_type == VarType::INT || left_type == VarType::FLOAT) {
        if (right_type == VarType::INT || right_type == VarType::FLOAT) {
            m_inferred_type = VarType::INT;
        }
    }
}

NodeType ModNode::type() const {
    return NodeType::MOD;
}
