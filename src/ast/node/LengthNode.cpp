#include "texttemplator/ast/node/LengthNode.h"
#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/IndexNode.h"
#include "texttemplator/ast/node/UnOpExprNode.h"
#include "texttemplator/variable/Variable.h"


LengthNode::LengthNode(logger_ptr_t logger, Position position, std::unique_ptr<ExprNode>&& operand):
    UnOpExprNode(logger, position, std::move(operand)) {}

bool LengthNode::get_int(i64_t& number) const {
    if (m_operand->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_operand.get())->init();
    }
    str_t operand;
    bool a = m_operand->get_str(operand);
    if (a) {
        number = operand.size();
        return true;
    }
    return false;
}

VarType LengthNode::value_type() const {
    VarType operand_type = m_operand->value_type();
    if (operand_type == VarType::STRING) {
        return VarType::INT;
    }
    throw RuntimeException::type_error_invalid_expression(m_position);
}

NodeType LengthNode::type() const {
    return NodeType::LENGTH;
}
