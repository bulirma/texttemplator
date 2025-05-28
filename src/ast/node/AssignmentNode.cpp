#include "texttemplator/ast/node/AssignmentNode.h"

#include <memory>
#include <stdexcept>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/BinOpExprNode.h"
#include "texttemplator/ast/node/IndexNode.h"
#include "texttemplator/ast/node/Node.h"
#include "texttemplator/ast/node/NodeType.h"
#include "texttemplator/ast/node/VarNode.h"
#include "texttemplator/exception/RuntimeException.h"
#include "texttemplator/variable/BoolVariable.h"
#include "texttemplator/variable/FloatVariable.h"
#include "texttemplator/variable/IntVariable.h"
#include "texttemplator/variable/StrVariable.h"
#include "texttemplator/variable/NilVariable.h"
#include "texttemplator/variable/Variable.h"


AssignmentNode::AssignmentNode(logger_ptr_t logger, Position position, std::shared_ptr<Memory> memory):
    BinOpExprNode(logger, position), m_memory(memory) {}

AssignmentNode::AssignmentNode(logger_ptr_t logger,
                               Position position,
                               std::shared_ptr<Memory> memory,
                               std::unique_ptr<ExprNode>&& left,
                               std::unique_ptr<ExprNode>&& right):
    BinOpExprNode(logger, position, std::move(left), std::move(right)), m_memory(memory) {}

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
    if (m_right->inferred_type() == VarType::UNDEFINED) {
        m_right->infer_type();
    }
    VarNode* left = nullptr;
    IndexNode* left_indexnode = nullptr;
    if (m_left->type() == NodeType::VAR) {
        left = dynamic_cast<VarNode*>(m_left.get()); 
        left->infer_type();
    } else if (m_left->type() == NodeType::INDEX) {
        left_indexnode = dynamic_cast<IndexNode*>(m_left.get()); 
        if (left_indexnode->m_left->type() != NodeType::VAR) {
            throw RuntimeException::type_error_var_expected_as_assignment_indexed_target(m_position);
        }
        VarNode* left_var = dynamic_cast<VarNode*>(left_indexnode->m_left.get());
        //if (left_var->inferred_type() == VarType::NIL || left_var->inferred_type() == VarType::UNDEFINED) {
        if (left_var->inferred_type() == VarType::NIL) {
            m_memory->change_to_assoc_var(left_var->var_id());
            left_var->m_inferred_type = VarType::ASSOC_ARR;
        } else if (left_var->inferred_type() != VarType::ASSOC_ARR) {
            throw RuntimeException::type_error_indexed_var_must_be_assoc_array(m_position);
        }
    } else {
        throw std::logic_error("Left node of an assignment can be either VarNode or IndexNode");
    }
    m_left->infer_type();
    VarType left_value_type = m_left->inferred_type();
    VarType right_value_type = m_right->inferred_type();
    ts_t var_id = left != nullptr ? left->var_id() : left_indexnode->get_var_id();
    if ((left != nullptr && left_value_type == VarType::NIL) || left_value_type != right_value_type) {
        std::unique_ptr<Variable>&& variable = nullptr;
        switch (right_value_type) {
            case VarType::INT:
                variable = std::make_unique<IntVariable>(var_id);
                break;
            case VarType::FLOAT:
                variable = std::make_unique<FloatVariable>(var_id);
                break;
            case VarType::BOOL:
                variable = std::make_unique<BoolVariable>(var_id);
                break;
            case VarType::STRING:
                variable = std::make_unique<StrVariable>(var_id);
                break;
            case VarType::ASSOC_ARR: {
                if (m_right->type() == NodeType::VAR) {
                    VarNode* right = dynamic_cast<VarNode*>(m_right.get());
                    left->m_var_id = right->var_id();
                } else {
                    IndexNode* right = dynamic_cast<IndexNode*>(m_right.get());
                    left->m_var_id = right->get_var_id();
                }
                break;
            }
            case VarType::NIL:
                if (left_value_type == VarType::NIL) {
                    break;
                }
                variable = std::make_unique<NilVariable>(var_id);
                break;
            case VarType::UNDEFINED:
                throw RuntimeException::type_error_undefined_type(m_position);
                break;
        }
        if (variable != nullptr) {
            m_memory->set_var(var_id, std::move(variable));
        }
    }
    m_inferred_type = right_value_type;
    m_left->m_inferred_type = m_inferred_type;
}

NodeType AssignmentNode::type() const {
    return NodeType::ASSIGN;
}

ValidEvalSubResult AssignmentNode::eval(str_t& output) {
    Node::log_begin_eval();

    VarNode* left = nullptr;
    IndexNode* left_indexnode = nullptr;
    if (m_left->type() == NodeType::VAR) {
        left = dynamic_cast<VarNode*>(m_left.get()); 
    } else if (m_left->type() == NodeType::INDEX) {
        left_indexnode = dynamic_cast<IndexNode*>(m_left.get()); 
        if (left_indexnode->m_left->type() != NodeType::VAR) {
            throw RuntimeException::type_error_var_expected_as_assignment_indexed_target(m_position);
        }
        VarNode* left_var = dynamic_cast<VarNode*>(left_indexnode->m_left.get());
        //if (left_var->inferred_type() == VarType::NIL || left_var->inferred_type() == VarType::UNDEFINED) {
        if (left_var->inferred_type() == VarType::NIL) {
            m_memory->change_to_assoc_var(left_var->var_id());
            left_var->m_inferred_type = VarType::ASSOC_ARR;
        } else if (left_var->inferred_type() != VarType::ASSOC_ARR) {
            throw RuntimeException::type_error_indexed_var_must_be_assoc_array(m_position);
        }
    } else {
        throw std::logic_error("Left node of an assignment can be either VarNode or IndexNode");
    }

    VarType left_value_type = m_left->inferred_type();
    VarType right_value_type = m_right->inferred_type();
    ts_t var_id = left != nullptr ? left->var_id() : left_indexnode->get_var_id();
    if (left_value_type != right_value_type) {
        std::unique_ptr<Variable>&& variable = nullptr;
        switch (right_value_type) {
            case VarType::INT: {
                i64_t value;
                bool va = m_right->get_int(value);
                if (!va) {
                    throw RuntimeException::type_error_value_not_available(m_position);
                }
                variable = std::make_unique<IntVariable>(var_id, value);
                break;
            }
            case VarType::FLOAT: {
                dbl_t value;
                bool va = m_right->get_float(value);
                if (!va) {
                    throw RuntimeException::type_error_value_not_available(m_position);
                }
                variable = std::make_unique<FloatVariable>(var_id, value);
                break;
            }
            case VarType::BOOL: {
                bool value;
                bool va = m_right->get_bool(value);
                if (!va) {
                    throw RuntimeException::type_error_value_not_available(m_position);
                }
                variable = std::make_unique<BoolVariable>(var_id, value);
                break;
            }
            case VarType::STRING: {
                std::string text;
                bool ta = m_right->get_str(text);
                if (!ta) {
                    throw RuntimeException::type_error_value_not_available(m_position);
                }
                variable = std::make_unique<StrVariable>(var_id, text);
                break;
            }
            case VarType::ASSOC_ARR: {
                if (m_right->type() == NodeType::VAR) {
                    VarNode* right = dynamic_cast<VarNode*>(m_right.get());
                    left->m_var_id = right->var_id();
                } else {
                    IndexNode* right = dynamic_cast<IndexNode*>(m_right.get());
                    left->m_var_id = right->get_var_id();
                }
                break;
            }
            case VarType::NIL: {
                variable = std::make_unique<NilVariable>(var_id);
                break;
            }
            case VarType::UNDEFINED:
                throw RuntimeException::type_error_undefined_type(m_position);
                break;
        }
        m_memory->set_var(var_id, std::move(variable));
    } else {
        switch (right_value_type) {
            case VarType::INT: {
                i64_t value;
                bool va = m_right->get_int(value);
                if (!va) {
                    throw RuntimeException::type_error_value_not_available(m_position);
                }
                IntVariable* var = dynamic_cast<IntVariable*>(m_memory->get_var(var_id));
                var->value(value);
                break;
            }
            case VarType::FLOAT: {
                dbl_t value;
                bool va = m_right->get_float(value);
                if (!va) {
                    throw RuntimeException::type_error_value_not_available(m_position);
                }
                FloatVariable* var = dynamic_cast<FloatVariable*>(m_memory->get_var(var_id));
                var->value(value);
                break;
            }
            case VarType::BOOL: {
                bool value;
                bool va = m_right->get_bool(value);
                if (!va) {
                    throw RuntimeException::type_error_value_not_available(m_position);
                }
                BoolVariable* var = dynamic_cast<BoolVariable*>(m_memory->get_var(var_id));
                var->value(value);
                break;
            }
            case VarType::STRING: {
                std::string text;
                bool ta = m_right->get_str(text);
                if (!ta) {
                    throw RuntimeException::type_error_value_not_available(m_position);
                }
                StrVariable* var = dynamic_cast<StrVariable*>(m_memory->get_var(var_id));
                var->value(text);
                break;
            }
            case VarType::ASSOC_ARR: {
                if (m_right->type() == NodeType::VAR) {
                    VarNode* right = dynamic_cast<VarNode*>(m_right.get());
                    left->m_var_id = right->var_id();
                } else {
                    IndexNode* right = dynamic_cast<IndexNode*>(m_right.get());
                    left->m_var_id = right->get_var_id();
                }
                break;
            }
            case VarType::NIL:
                // should just pass
                break;
            case VarType::UNDEFINED:
                throw RuntimeException::type_error_undefined_type(m_position);
                break;
        }
    }
    if (m_is_silent) { return ValidEvalSubResult::FINISHED; }
    str_t text;
    bool ta = get_str(text);
    if (!ta) {
        throw RuntimeException::type_error_value_not_available(m_position);
    }
    output += text;
    return ValidEvalSubResult::FINISHED;
}
