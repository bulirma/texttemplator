#include "texttemplator/ast/node/LengthNode.h"
#include "texttemplator/Alias.h"
#include "texttemplator/variable/Variable.h"


LengthNode::LengthNode(std::unique_ptr<ExprNode>&& operand): m_operand(std::move(operand)) {}

//bool LengthNode::is_intifiable() const {
//    return false;
//}
//
//bool LengthNode::is_floatifiable() const {
//    return false;
//}
//
//bool LengthNode::is_boolifiable() const {
//    return false;
//}
//
//bool LengthNode::is_stringifiable() const {
//    return false;
//}

bool LengthNode::get_int(i64_t& number) const {
    str_t operand;
    bool a = m_operand->get_str(operand);
    if (a) {
        number = operand.size();
        return true;
    }
    return false;
}

void LengthNode::infer_type() {
    VarType operand_type = m_operand->m_inferred_type;
    if (operand_type == VarType::STRING) {
        m_inferred_type = VarType::INT;
    }
}

NodeType LengthNode::type() const {
    return NodeType::LENGTH;
}
