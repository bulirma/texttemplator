#include "texttemplator/ast/node/IndexNode.h"

#include <memory>
#include <stdexcept>
#include <string>


#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/BinOpExprNode.h"
#include "texttemplator/ast/node/Node.h"
#include "texttemplator/ast/node/NodeType.h"
#include "texttemplator/ast/node/VarNode.h"
#include "texttemplator/exception/Message.h"
#include "texttemplator/exception/RuntimeException.h"
#include "texttemplator/variable/AssocArrVariable.h"
#include "texttemplator/variable/BoolVariable.h"
#include "texttemplator/variable/FloatVariable.h"
#include "texttemplator/variable/IntVariable.h"
#include "texttemplator/variable/StrVariable.h"
#include "texttemplator/variable/Variable.h"


IndexNode::IndexNode(logger_ptr_t logger,
                     Position position, 
                     std::shared_ptr<Memory> memory,
                     std::unique_ptr<ExprNode>&& left,
                     std::unique_ptr<ExprNode>&& right):
    BinOpExprNode(logger, position, std::move(left), std::move(right)), m_memory(memory) {}

bool IndexNode::get_int(i64_t& number) const {
    if (m_left->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_left.get())->init();
    }
    if (m_right->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_right.get())->init();
    }
    if (value_type() != VarType::INT) {
        return false;
    }
    IntVariable* var = dynamic_cast<IntVariable*>(m_memory->get_var(get_var_id()));
    number = var->value();
    return true;
}

bool IndexNode::get_float(dbl_t& number) const {
    if (m_left->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_left.get())->init();
    }
    if (m_right->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_right.get())->init();
    }
    if (value_type() != VarType::FLOAT) {
        return false;
    }
    FloatVariable* var = dynamic_cast<FloatVariable*>(m_memory->get_var(get_var_id()));
    number = var->value();
    return true;
}

bool IndexNode::get_bool(bool& value) const {
    if (m_left->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_left.get())->init();
    }
    if (m_right->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_right.get())->init();
    }
    if (value_type() != VarType::FLOAT) {
        return false;
    }
    BoolVariable* var = dynamic_cast<BoolVariable*>(m_memory->get_var(get_var_id()));
    value = var->value();
    return true;
}

bool IndexNode::get_str(str_t& text) const {
    if (m_left->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_left.get())->init();
    }
    if (m_right->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_right.get())->init();
    }
    if (value_type() != VarType::STRING) {
        return false;
    }
    if (m_left->value_type() == VarType::STRING) {
        str_t left;
        i64_t right;
        bool la = m_left->get_str(left);
        bool ra = m_right->get_int(right);
        if (la && ra) {
            text = std::string(1, left[right]);
            return true;
        }
        return false;
    }
    StrVariable* var = dynamic_cast<StrVariable*>(m_memory->get_var(get_var_id()));
    text = var->value();
    return true;
}

AssocArrVariable* IndexNode::get_left_assoc() const {
    if (m_left->value_type() == VarType::STRING) {
        throw std::logic_error("should not be called on index with string variable/literal");
    }
    Variable* left_var;
    if (m_left->type() == NodeType::VAR) {
        left_var = dynamic_cast<VarNode*>(m_left.get())->get_var();
    } else /* NodeType::INDEX */ {
        ts_t left_var_id = dynamic_cast<IndexNode*>(m_left.get())->get_var_id();
        left_var = m_memory->get_var(left_var_id);
    }
    return dynamic_cast<AssocArrVariable*>(left_var);
}

ts_t IndexNode::get_var_id() const {
    str_t varname;
    bool pa = false;
    switch (m_right->value_type()) {
        case VarType::INT: {
            i64_t value;
            pa = m_right->get_int(value);
            varname = std::to_string(value);
            break;
        }
        case VarType::FLOAT: {
            dbl_t value;
            pa = m_right->get_float(value);
            varname = std::to_string(value);
            break;
        }
        case VarType::STRING:
            pa = m_right->get_str(varname);
            break;
        default:
            throw RuntimeException::type_error_not_stringifiable(m_position);
            break;
    }
    if (!pa) {
        throw RuntimeException::type_error_value_not_available(m_position);
    }
    return get_left_assoc()->get_var_id(varname);
}

void IndexNode::init() {
    NodeType left_node_type = m_left->type();
    switch (left_node_type) {
        case NodeType::VAR:
        case NodeType::INDEX:
            break;
        default:
            return;
    }
    VarType left_type = m_left->value_type();
    if (left_type == VarType::NIL) {
        ts_t var_id;
        if (left_node_type == NodeType::VAR) {
            var_id = dynamic_cast<VarNode*>(m_left.get())->get_var()->id();
        } else {
            var_id = dynamic_cast<IndexNode*>(m_left.get())->get_var_id();
        }
        m_memory->change_to_assoc_var(var_id);
    }
}

VarType IndexNode::value_type() const {
    NodeType left_node_type = m_left->type();
    switch (left_node_type) {
        case NodeType::VAR:
        case NodeType::INDEX:
        case NodeType::RANGE:
        case NodeType::STR:
            break;
        default:
            throw RuntimeException::type_error_invalid_expression(m_position);
    }
    VarType left_type = m_left->value_type();
    if (left_type == VarType::ASSOC_ARR) {
        str_t varname;
        bool va;
        switch (m_right->value_type()) {
            case VarType::STRING:
                va = m_right->get_str(varname);
                if (!va) {
                    throw RuntimeException::type_error_invalid_expression(m_position);
                }
                break;
            case VarType::INT: {
                i64_t index;
                va = m_right->get_int(index);
                if (!va) {
                    throw RuntimeException::type_error_invalid_expression(m_position);
                }
                varname = std::to_string(index);
                break;
            }
            case VarType::FLOAT: {
                dbl_t index;
                va = m_right->get_float(index);
                if (!va) { 
                    throw RuntimeException::type_error_invalid_expression(m_position);
                }
                varname = std::to_string(index);
                break;
            }
            default:
                throw RuntimeException::type_error_invalid_expression(m_position);
        }
        Variable* left_var;
        if (left_node_type == NodeType::VAR) {
            left_var = dynamic_cast<VarNode*>(m_left.get())->get_var();
        } else /* NodeType::INDEX */ {
            ts_t assoc_var_id = dynamic_cast<IndexNode*>(m_left.get())->get_var_id();
            left_var = m_memory->get_var(assoc_var_id);
        }
        AssocArrVariable* left_assoc = dynamic_cast<AssocArrVariable*>(left_var);
        Variable* var = m_memory->get_var(left_assoc->get_var_id(varname));
        return var->type();
    }
    VarType right_type = m_right->value_type();
    if (left_type == VarType::STRING && right_type == VarType::INT) {
        return VarType::STRING;
    }
    throw RuntimeException::type_error_invalid_expression(m_position);
}

NodeType IndexNode::type() const {
    return NodeType::INDEX;
}

void IndexNode::print_tree(std::ostream& os, [[maybe_unused]] ts_t indent_level) const {
    os << NodeTypeRepr[static_cast<ts_t>(type())] << PARENTH_OPEN;
    Node::print_header(os);
    os << SPACE << PIPE << SPACE;
    m_left->print_tree(os);
    os << BRACKET_OPEN;
    m_right->print_tree(os);
    os << BRACKET_CLOSE << PARENTH_CLOSE;
}
