#include "texttemplator/ast/node/AssignmentNode.h"

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/Node.h"


//bool AssignmentNode::is_intifiable() const {
//    return false;
//}
//
//bool AssignmentNode::is_floatifiable() const {
//    return false;
//}
//
//bool AssignmentNode::is_boolifiable() const {
//    return false;
//}
//
//bool AssignmentNode::is_stringifiable() const {
//    return false;
//}

bool AssignmentNode::get_int(i64_t& number) const {
    return m_right->get_int(number);
}

bool AssignmentNode::get_float(dbl_t& number) const {
    return m_right->get_float(number);
}

bool AssignmentNode::get_bool(bool& value) const {
    return m_right->get_bool(value);
}

bool AssignmentNode::get_str(str_t& text) const {
    return m_right->get_str(text);
}

void AssignmentNode::infer_type() {
    m_inferred_type = m_right->m_inferred_type;
}

NodeType AssignmentNode::type() const {
    return NodeType::SUM;
}
