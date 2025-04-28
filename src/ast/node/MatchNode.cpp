#include "texttemplator/ast/node/MatchNode.h"

#include <regex>

#include "texttemplator/ast/node/Node.h"


MatchNode::MatchNode(logger_ptr_t logger, Position position): BinOpExprNode(logger, position) {}

MatchNode::MatchNode(logger_ptr_t logger,
                     Position position,
                     std::unique_ptr<ExprNode>&& left,
                     std::unique_ptr<ExprNode>&& right):
    BinOpExprNode(logger, position, std::move(left), std::move(right)) {}

//bool MatchNode::is_intifiable() const {
//    return false;
//}
//
//bool MatchNode::is_floatifiable() const {
//    return false;
//}
//
//bool MatchNode::is_boolifiable() const {
//    return false;
//}
//
//bool MatchNode::is_stringifiable() const {
//    return false;
//}

bool MatchNode::get_bool(bool& value) const {
    str_t left, right;
    bool la = m_left->get_str(left);
    bool ra = m_left->get_str(right);
    if (la && ra) {
        std::regex pattern(right);
        value = std::regex_search(left, pattern);
        return true;
    }
    return false;
}

void MatchNode::infer_type() {
    VarType left_type = m_left->m_inferred_type;
    VarType right_type = m_right->m_inferred_type;
    if (left_type == VarType::STRING && right_type == VarType::STRING) {
        m_inferred_type = VarType::BOOL;
    }
}

NodeType MatchNode::type() const {
    return NodeType::MATCH;
}

void MatchNode::eval(str_t& output) {
}
