#include "texttemplator/ast/node/IndexNode.h"

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/BinOpExprNode.h"
#include "texttemplator/ast/node/Node.h"
#include "texttemplator/ast/node/VarNode.h"
#include "texttemplator/variable/AssocArrVariable.h"
#include "texttemplator/variable/BoolVariable.h"
#include "texttemplator/variable/FloatVariable.h"
#include "texttemplator/variable/IntVariable.h"
#include "texttemplator/variable/StrVariable.h"
#include "texttemplator/variable/Variable.h"
#include <string>


//IndexNode::IndexNode(AssocArrVariable* memory,
//                     std::unique_ptr<ExprNode>&& left,
//                     std::unique_ptr<ExprNode>&& right):
//    BinOpExprNode(std::move(left), std::move(right)), m_memory(memory), m_variable_ptr(nullptr) {}

IndexNode::IndexNode(logger_ptr_t logger,
                     Position position, 
                     std::unique_ptr<ExprNode>&& left,
                     std::unique_ptr<ExprNode>&& right):
    BinOpExprNode(logger, position, std::move(left), std::move(right)), m_variable_ptr(nullptr) {}

//bool IndexNode::is_intifiable() const {
//    return false;
//}
//
//bool IndexNode::is_floatifiable() const {
//    return false;
//}
//
//bool IndexNode::is_boolifiable() const {
//    return false;
//}
//
//bool IndexNode::is_stringifiable() const {
//    return false;
//}

bool IndexNode::get_int(i64_t& number) const {
    if (m_variable_ptr != nullptr && m_variable_ptr->type() == VarType::INT) {
        number = dynamic_cast<IntVariable*>(m_variable_ptr)->value();
        return true;
    }
    return false;
}

bool IndexNode::get_float(dbl_t& number) const {
    if (m_variable_ptr != nullptr && m_variable_ptr->type() == VarType::FLOAT) {
        number = dynamic_cast<FloatVariable*>(m_variable_ptr)->value();
        return true;
    }
    return false;
}

bool IndexNode::get_bool(bool& value) const {
    if (m_variable_ptr != nullptr && m_variable_ptr->type() == VarType::BOOL) {
        value = dynamic_cast<BoolVariable*>(m_variable_ptr)->value();
        return true;
    }
    return false;
}

bool IndexNode::get_str(str_t& text) const {
    if (m_variable_ptr != nullptr && m_variable_ptr->type() == VarType::STRING) {
        text = dynamic_cast<StrVariable*>(m_variable_ptr)->value();
        return true;
    }
    if (m_inferred_type == VarType::STRING) {
        str_t left;
        i64_t right;
        bool la = m_left->get_str(left);
        bool ra = m_left->get_int(right);
        if (la && ra) {
            text = std::string(1, left[right]);
            return true;
        }
    }
    return false;
}

void IndexNode::infer_type() {
    if (m_left->type() != NodeType::VAR) { return; }
    VarType left_type = m_left->inferred_type();
    if (left_type == VarType::ASSOC_ARR) {
        str_t pointer;
        bool pa = m_right->get_str(pointer);
        if (pa) {
            Variable* left_var = dynamic_cast<VarNode*>(m_left.get())->m_varibale_ptr;
            AssocArrVariable* left_assoc = dynamic_cast<AssocArrVariable*>(left_var);
            m_variable_ptr = left_assoc->get_var(pointer);
            m_inferred_type = m_variable_ptr->type();
        }
        return;
    }
    VarType right_type = m_right->inferred_type();
    if (left_type == VarType::STRING && right_type == VarType::INT) {
        m_inferred_type = VarType::STRING;
    }
}

NodeType IndexNode::type() const {
    return NodeType::INDEX;
}

void IndexNode::eval(str_t& output) {

}
