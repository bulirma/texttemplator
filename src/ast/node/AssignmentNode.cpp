#include "texttemplator/ast/node/AssignmentNode.h"

#include <memory>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/BinOpExprNode.h"
#include "texttemplator/ast/node/IndexNode.h"
#include "texttemplator/ast/node/Node.h"
#include "texttemplator/ast/node/VarNode.h"
#include "texttemplator/variable/BoolVariable.h"
#include "texttemplator/variable/FloatVariable.h"
#include "texttemplator/variable/IntVariable.h"
#include "texttemplator/variable/StrVariable.h"
#include "texttemplator/variable/Variable.h"


AssignmentNode::AssignmentNode(logger_ptr_t logger, Position position, AssocArrVariable& memory):
    BinOpExprNode(logger, position), m_memory(memory) {}

AssignmentNode::AssignmentNode(logger_ptr_t logger,
                               Position position,
                               AssocArrVariable& memory,
                               std::unique_ptr<ExprNode>&& left,
                               std::unique_ptr<ExprNode>&& right):
    BinOpExprNode(logger, position, std::move(left), std::move(right)), m_memory(memory) {}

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
    m_right->infer_type();
    VarNode* left = nullptr;
    IndexNode* left_indexnode = nullptr;
    if (m_left->type() == NodeType::VAR) {
        left = dynamic_cast<VarNode*>(m_left.get()); 
    } else /* NodeType::INDEX */ {
        left_indexnode = dynamic_cast<IndexNode*>(m_left.get()); 
    }
    VarType left_value_type = m_left->inferred_type();
    VarType right_value_type = m_right->inferred_type();
    const std::string& varname = left != nullptr ? left->m_variable_ptr->name() : left_indexnode->get_var()->name();
    const std::string& fullname =
        left != nullptr ? left->m_variable_ptr->fullname() : left_indexnode->get_var()->fullname();
    if (left_value_type == VarType::UNDEFINED) {
        std::unique_ptr<Variable>&& variable = nullptr;
        switch (right_value_type) {
            case VarType::INT:
                variable = std::make_unique<IntVariable>(varname, fullname, 0);
                break;
            case VarType::FLOAT:
                variable = std::make_unique<FloatVariable>(varname, fullname, 0);
                break;
            case VarType::BOOL:
                variable = std::make_unique<BoolVariable>(varname, fullname, false);
                break;
            case VarType::STRING:
                variable = std::make_unique<StrVariable>(varname, fullname, "");
                break;
            case VarType::ASSOC_ARR: {
                VarNode* right = dynamic_cast<VarNode*>(m_right.get());
                left->m_variable_ptr = right->m_variable_ptr;
                break;
            }
            case VarType::NIL:
                variable = std::make_unique<NilVariable>(varname, fullname);
                break;
            case VarType::UNDEFINED:
                // TODO: error
                break;
        }
        if (variable != nullptr) {
            m_memory.set_var(fullname, std::move(variable));
        }
    }
    m_inferred_type = right_value_type;
    m_left->m_inferred_type = m_inferred_type;
}

NodeType AssignmentNode::type() const {
    return NodeType::ASSIGN;
}

void AssignmentNode::eval(str_t& output) {
    if (m_left->type() != NodeType::VAR) {
        // TODO: error
    }
    VarNode* left = dynamic_cast<VarNode*>(m_left.get());
    VarType left_value_type = m_left->inferred_type();
    VarType right_value_type = m_right->inferred_type();
    const std::string& varname = left->m_variable_ptr->name();
    const std::string& fullname = left->m_variable_ptr->fullname();
    if (left_value_type != right_value_type) {
        std::unique_ptr<Variable>&& variable = nullptr;
        switch (right_value_type) {
            case VarType::INT: {
                i64_t value;
                bool va = m_right->get_int(value);
                if (!va) {
                    // TODO: error
                }
                variable = std::make_unique<IntVariable>(varname, fullname, value);
                break;
            }
            case VarType::FLOAT: {
                dbl_t value;
                bool va = m_right->get_float(value);
                if (!va) {
                    // TODO: error
                }
                variable = std::make_unique<FloatVariable>(varname, fullname, value);
                break;
            }
            case VarType::BOOL: {
                bool value;
                bool va = m_right->get_bool(value);
                if (!va) {
                    // TODO: error
                }
                variable = std::make_unique<BoolVariable>(varname, fullname, value);
                break;
            }
            case VarType::STRING: {
                std::string text;
                bool ta = m_right->get_str(text);
                if (!ta) {
                    // TODO: error
                }
                variable = std::make_unique<StrVariable>(varname, fullname, text);
                break;
            }
            case VarType::ASSOC_ARR: {
                VarNode* right = dynamic_cast<VarNode*>(m_right.get());
                left->m_variable_ptr = right->m_variable_ptr;
                break;
            }
            case VarType::NIL: {
                variable = std::make_unique<NilVariable>(varname, fullname);
                break;
            }
            case VarType::UNDEFINED:
                // TODO: error
                break;
        }
        m_memory.set_var(fullname, std::move(variable));
    } else {
        switch (right_value_type) {
            case VarType::INT: {
                i64_t value;
                bool va = m_right->get_int(value);
                if (!va) {
                    // TODO: error
                }
                IntVariable* var = dynamic_cast<IntVariable*>(m_memory.get_var(fullname));
                var->value(value);
                break;
            }
            case VarType::FLOAT: {
                dbl_t value;
                bool va = m_right->get_float(value);
                if (!va) {
                    // TODO: error
                }
                FloatVariable* var = dynamic_cast<FloatVariable*>(m_memory.get_var(fullname));
                var->value(value);
                break;
            }
            case VarType::BOOL: {
                bool value;
                bool va = m_right->get_bool(value);
                if (!va) {
                    // TODO: error
                }
                BoolVariable* var = dynamic_cast<BoolVariable*>(m_memory.get_var(fullname));
                var->value(value);
                break;
            }
            case VarType::STRING: {
                std::string text;
                bool ta = m_right->get_str(text);
                if (!ta) {
                    // TODO: error
                }
                StrVariable* var = dynamic_cast<StrVariable*>(m_memory.get_var(fullname));
                var->value(text);
                break;
            }
            case VarType::ASSOC_ARR: {
                VarNode* right = dynamic_cast<VarNode*>(m_right.get());
                left->m_variable_ptr = right->m_variable_ptr;
                break;
            }
            case VarType::NIL:
                // should just pass
                break;
            case VarType::UNDEFINED:
                // TODO: error
                break;
        }
    }
    str_t text;
    bool ta = get_str(text);
    if (!ta) {
        // TODO: error
    }
    output += text;
}
