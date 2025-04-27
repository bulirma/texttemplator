#include "texttemplator/ast/node/VarNode.h"
#include "texttemplator/ast/node/FloatNode.h"
#include "texttemplator/variable/BoolVariable.h"
#include "texttemplator/variable/FloatVariable.h"
#include "texttemplator/variable/IntVariable.h"
#include "texttemplator/variable/StrVariable.h"
#include "texttemplator/variable/Variable.h"
#include <string>


VarNode::VarNode(logger_ptr_t logger, Position position, Variable* varibale_ptr):
    ExprNode(logger, position), m_varibale_ptr(varibale_ptr) {}

bool VarNode::equal_tree(const Node& other) const {
    if (!ExprNode::equal_tree(other)) { return false; }
    const VarNode& o = dynamic_cast<const VarNode&>(other);
    return m_varibale_ptr == o.m_varibale_ptr;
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
        IntVariable* variable = dynamic_cast<IntVariable*>(m_varibale_ptr);
        number = variable->value();
        return true;
    }
    return false;
}

bool VarNode::get_float(dbl_t& number) const {
    if (m_inferred_type == VarType::FLOAT) {
        FloatVariable* variable = dynamic_cast<FloatVariable*>(m_varibale_ptr);
        number = variable->value();
        return true;
    }
    return false;
}

bool VarNode::get_bool(bool& value) const {
    if (m_inferred_type == VarType::FLOAT) {
        BoolVariable* variable = dynamic_cast<BoolVariable*>(m_varibale_ptr);
        value = variable->value();
        return true;
    }
    return false;
}

bool VarNode::get_str(str_t& text) const {
    if (m_inferred_type == VarType::STRING) {
        StrVariable* variable = dynamic_cast<StrVariable*>(m_varibale_ptr);
        text = variable->value();
        return true;
    }
    return false;
}

void VarNode::infer_type() {
    m_inferred_type = m_varibale_ptr->type();
}

//VarType VarNode::expr_type() const {
//    return m_varibale_ptr->type();
//}

NodeType VarNode::type() const {
    return NodeType::VAR;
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
