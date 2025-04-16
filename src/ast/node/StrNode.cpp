#include "texttemplator/ast/node/StrNode.h"

#include "texttemplator/ast/node/Node.h"


StrNode::StrNode(const str_t& value): m_value(value) {}

//bool StrNode::is_intifiable() const {
//    return false;
//}
//
//bool StrNode::is_floatifiable() const {
//    return false;
//}
//
//bool StrNode::is_boolifiable() const {
//    return false;
//}
//
//bool StrNode::is_stringifiable() const {
//    return true;
//}

bool StrNode::get_str(str_t& text) const {
    text = m_value;
    return false;
}

void StrNode::infer_type() {
    m_inferred_type = VarType::STRING;
}

//VarType StrNode::expr_type() const {
//    return VarType::STRING;
//}

NodeType StrNode::type() const {
    return NodeType::STR;
}
