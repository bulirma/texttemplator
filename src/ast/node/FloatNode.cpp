#include "texttemplator/ast/node/FloatNode.h"

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/Node.h"
#include "texttemplator/variable/Variable.h"
#include <string>


FloatNode::FloatNode(logger_ptr_t logger, Position position, dbl_t value):
    ExprNode(logger, position), m_value(value) {}

//bool FloatNode::is_intifiable() const {
//    return false;
//}
//
//bool FloatNode::is_floatifiable() const {
//    return true;
//}
//
//bool FloatNode::is_boolifiable() const {
//    return true;
//}
//
//bool FloatNode::is_stringifiable() const {
//    return true;
//}

bool FloatNode::get_float(dbl_t& number) const {
    number = m_value;
    return true;
}

void FloatNode::infer_type() {
    m_inferred_type = VarType::FLOAT;
}

//VarType FloatNode::expr_type() const {
//    return VarType::FLOAT;
//}

NodeType FloatNode::type() const {
    return NodeType::FLOAT;
}

void FloatNode::eval(str_t& output) {
    output += std::to_string(m_value);
}
