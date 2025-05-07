#include "texttemplator/ast/node/NotNode.h"
#include "texttemplator/ast/node/UnOpExprNode.h"
#include "texttemplator/variable/Variable.h"


NotNode::NotNode(logger_ptr_t logger, Position position, std::unique_ptr<ExprNode>&& operand):
    UnOpExprNode(logger, position), m_operand(std::move(operand)) {}

//bool NotNode::is_intifiable() const {
//    return false;
//}
//
//bool NotNode::is_floatifiable() const {
//    return false;
//}
//
//bool NotNode::is_boolifiable() const {
//    return false;
//}
//
//bool NotNode::is_stringifiable() const {
//    return false;
//}

bool NotNode::get_bool(bool& value) const {
    bool operand;
    bool a = m_operand->get_bool(operand);
    if (a) {
        value = !operand;
        return true;
    }
    return false;
}

void NotNode::infer_type() {
    UnOpExprNode::infer_type();
    VarType operand_type = m_operand->inferred_type();
    if (operand_type == VarType::BOOL) {
        m_inferred_type = VarType::BOOL;
    }
}

NodeType NotNode::type() const {
    return NodeType::NOT;
}
