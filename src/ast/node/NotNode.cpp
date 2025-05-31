#include "texttemplator/ast/node/NotNode.h"
#include "texttemplator/ast/node/IndexNode.h"
#include "texttemplator/ast/node/UnOpExprNode.h"
#include "texttemplator/variable/Variable.h"


NotNode::NotNode(logger_ptr_t logger, Position position, std::unique_ptr<ExprNode>&& operand):
    UnOpExprNode(logger, position), m_operand(std::move(operand)) {}

bool NotNode::get_bool(bool& value) const {
    if (m_operand->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_operand.get())->init();
    }
    bool operand;
    bool a = m_operand->get_bool(operand);
    if (a) {
        value = !operand;
        return true;
    }
    return false;
}

VarType NotNode::value_type() const {
    VarType operand_type = m_operand->value_type();
    if (operand_type == VarType::BOOL) {
        return VarType::BOOL;
    }
    throw RuntimeException::type_error_invalid_expression(m_position);
}

NodeType NotNode::type() const {
    return NodeType::NOT;
}
