#include "texttemplator/ast/node/VarNode.h"

#include <string>

#include "texttemplator/ast/node/Node.h"
#include "texttemplator/exception/Message.h"
#include "texttemplator/exception/RuntimeException.h"
#include "texttemplator/variable/BoolVariable.h"
#include "texttemplator/variable/FloatVariable.h"
#include "texttemplator/variable/IntVariable.h"
#include "texttemplator/variable/StrVariable.h"
#include "texttemplator/variable/Variable.h"


VarNode::VarNode(logger_ptr_t logger, Position position, std::shared_ptr<Memory> memory, ts_t var_id):
    ExprNode(logger, position), m_memory(memory), m_var_id(var_id) {}

bool VarNode::get_int(i64_t& number) const {
    if (m_inferred_type == VarType::INT) {
        IntVariable* variable = dynamic_cast<IntVariable*>(get_var());
        number = variable->value();
        return true;
    }
    return false;
}

bool VarNode::get_float(dbl_t& number) const {
    if (m_inferred_type == VarType::FLOAT) {
        FloatVariable* variable = dynamic_cast<FloatVariable*>(get_var());
        number = variable->value();
        return true;
    }
    if (m_inferred_type == VarType::INT) {
        IntVariable* variable = dynamic_cast<IntVariable*>(get_var());
        number = variable->value();
        return true;
    }
    return false;
}

bool VarNode::get_bool(bool& value) const {
    if (m_inferred_type == VarType::BOOL) {
        BoolVariable* variable = dynamic_cast<BoolVariable*>(get_var());
        value = variable->value();
        return true;
    }
    return false;
}

bool VarNode::get_str(str_t& text) const {
    if (m_inferred_type == VarType::STRING) {
        StrVariable* variable = dynamic_cast<StrVariable*>(get_var());
        text = variable->value();
        return true;
    }
    return false;
}

Variable* VarNode::get_var() const {
    return m_memory->get_var(m_var_id);
}

void VarNode::infer_type() {
    m_inferred_type = get_var()->type();
}

NodeType VarNode::type() const {
    return NodeType::VAR;
}

void VarNode::print_tree(std::ostream& os, [[maybe_unused]] ts_t indent_level) const {
    os << NodeTypeRepr[static_cast<ts_t>(type())] << PARENTH_OPEN;
    Node::print_header(os);
    os << PIPE << VarTypeRepr[static_cast<ts_t>(m_inferred_type)] << PIPE;
    os << SPACE << TICK << m_memory->get_var_name(m_var_id) << TICK << PARENTH_CLOSE;
}

ValidEvalSubResult VarNode::eval(str_t& output) {
    bool available = false;
    switch (m_inferred_type) {
        case VarType::INT: {
            i64_t number;
            available = get_int(number);
            if (available) {
                output += std::to_string(number);
            }
            break;
        }
        case VarType::FLOAT: {
            dbl_t number;
            available = get_float(number);
            if (available) {
                output += std::to_string(number);
            }
            break;
        }
        case VarType::STRING: {
            str_t text;
            available = get_str(text);
            output += text;
            break;
        }
        default:
            throw RuntimeException::type_error_not_stringifiable(m_position);
            break;
    }
    return ValidEvalSubResult::FINISHED;
}
