#include "texttemplator/ast/node/IntNode.h"

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/Node.h"
#include "texttemplator/variable/Variable.h"


IntNode::IntNode(i64_t value): m_value(value) {}

//bool IntNode::is_intifiable() const {
//    return true;
//}
//
//bool IntNode::is_floatifiable() const {
//    return true;
//}
//
//bool IntNode::is_boolifiable() const {
//    return true;
//}
//
//bool IntNode::is_stringifiable() const {
//    return true;
//}

bool IntNode::get_int(i64_t& number) const {
    number = m_value;
    return true;
}

bool IntNode::get_float(dbl_t& number) const {
    number = static_cast<dbl_t>(m_value);
    return true;
}

void IntNode::infer_type() {
    m_inferred_type = VarType::INT;
}

//VarType IntNode::expr_type() const {
//    return m_inferred_type;
//}

NodeType IntNode::type() const {
    return NodeType::INT;
}
