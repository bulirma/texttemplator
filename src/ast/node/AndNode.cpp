#include "texttemplator/ast/node/AndNode.h"

#include "texttemplator/ast/node/Node.h"


AndNode::AndNode(logger_ptr_t logger, Position position): BinOpExprNode(logger, position) {}

AndNode::AndNode(logger_ptr_t logger,
                 Position position,
                 std::unique_ptr<ExprNode>&& left,
                 std::unique_ptr<ExprNode>&& right):
    BinOpExprNode(logger, position, std::move(left), std::move(right)) {}

//bool AndNode::is_intifiable() const {
//    return false;
//}
//
//bool AndNode::is_floatifiable() const {
//    return false;
//}
//
//bool AndNode::is_boolifiable() const {
//    return false;
//}
//
//bool AndNode::is_stringifiable() const {
//    return false;
//}

bool AndNode::get_bool(bool& value) const {
    bool left, right;
    bool la = m_left->get_bool(left);
    bool ra = m_left->get_bool(right);
    if (la && ra) {
        value = left && right;
        return true;
    }
    return false;
}

void AndNode::infer_type() {
    VarType left_type = m_left->inferred_type();
    VarType right_type = m_right->inferred_type();
    if (left_type == VarType::BOOL && right_type == VarType::BOOL) {
        m_inferred_type = VarType::BOOL;
    }
}

NodeType AndNode::type() const {
    return NodeType::AND;
}
