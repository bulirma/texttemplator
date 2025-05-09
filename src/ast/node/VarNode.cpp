#include "texttemplator/ast/node/VarNode.h"

#include <string>

#include "texttemplator/exception/Message.h"
#include "texttemplator/variable/BoolVariable.h"
#include "texttemplator/variable/FloatVariable.h"
#include "texttemplator/variable/IntVariable.h"
#include "texttemplator/variable/StrVariable.h"
#include "texttemplator/variable/Variable.h"


VarNode::VarNode(logger_ptr_t logger, Position position, std::shared_ptr<Memory> memory, ts_t var_id):
    ExprNode(logger, position), m_memory(memory), m_var_id(var_id) {}

bool VarNode::equal_tree(const Node& other) const {
    if (!ExprNode::equal_tree(other)) { return false; }
    const VarNode& o = dynamic_cast<const VarNode&>(other);
    return m_var_id == o.m_var_id;
}

//bool VarNode::is_intifiable() const {
//    return false;
//}
//
//bool VarNode::is_floatifiable() const {
//    return false;
//}
//
//bool VarNode::is_boolifiable() const {
//    return false;
//}
//
//bool VarNode::is_stringifiable() const {
//    return false;
//}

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
    return false;
}

bool VarNode::get_bool(bool& value) const {
    if (m_inferred_type == VarType::FLOAT) {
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

//VarType VarNode::expr_type() const {
//    return m_varibale_ptr->type();
//}

NodeType VarNode::type() const {
    return NodeType::VAR;
}

void VarNode::print_tree(std::ostream& os, [[maybe_unused]] ts_t indent_level) const {
    os << "var" << PARENTH_OPEN;
    Node::print_header(os);
    os << PIPE << VarTypeRepr[static_cast<ts_t>(m_inferred_type)] << PIPE;
    os << SPACE << TICK << m_memory->get_var_name(m_var_id) << TICK << PARENTH_CLOSE;
    //os << SPACE << TICK << m_variable_ptr->id() << TICK << PARENTH_CLOSE;
}

void VarNode::eval(str_t& output) {
    switch (m_inferred_type) {
        case VarType::INT: {
            i64_t value;
            get_int(value);
            output = std::to_string(value);
            break;
        }
        case VarType::FLOAT: {
            dbl_t value;
            get_float(value);
            output = std::to_string(value);
            break;
        }
        default:
            // TODO: error
            break;
    }
}
