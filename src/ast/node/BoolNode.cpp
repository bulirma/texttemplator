#include "texttemplator/ast/node/BoolNode.h"

#include "texttemplator/ast/node/Node.h"


BoolNode::BoolNode(logger_ptr_t logger, Position position, bool value): ExprNode(logger, position), m_value(value) {}

//bool BoolNode::is_intifiable() const {
//    return false;
//}
//
//bool BoolNode::is_floatifiable() const {
//    return false;
//}
//
//bool BoolNode::is_boolifiable() const {
//    return true;
//}
//
//bool BoolNode::is_stringifiable() const {
//    return false;
//}

bool BoolNode::get_bool(bool& value) const {
    value = m_value;
    return true;
}

void BoolNode::infer_type() {
    m_inferred_type = VarType::BOOL;
}

//VarType BoolNode::expr_type() const {
//    return VarType::INT;
//}

NodeType BoolNode::type() const {
    return NodeType::BOOL;
}

void BoolNode::eval(str_t& output) {
    // TODO: error
}
