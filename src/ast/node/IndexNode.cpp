#include "texttemplator/ast/node/IndexNode.h"

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/BinOpExprNode.h"
#include "texttemplator/ast/node/Node.h"
#include "texttemplator/ast/node/VarNode.h"
#include "texttemplator/exception/Message.h"
#include "texttemplator/variable/AssocArrVariable.h"
#include "texttemplator/variable/BoolVariable.h"
#include "texttemplator/variable/FloatVariable.h"
#include "texttemplator/variable/IntVariable.h"
#include "texttemplator/variable/StrVariable.h"
#include "texttemplator/variable/Variable.h"
#include <stdexcept>
#include <string>


//IndexNode::IndexNode(AssocArrVariable* memory,
//                     std::unique_ptr<ExprNode>&& left,
//                     std::unique_ptr<ExprNode>&& right):
//    BinOpExprNode(std::move(left), std::move(right)), m_memory(memory), m_variable_ptr(nullptr) {}

IndexNode::IndexNode(logger_ptr_t logger,
                     Position position, 
                     std::unique_ptr<ExprNode>&& left,
                     std::unique_ptr<ExprNode>&& right):
    BinOpExprNode(logger, position, std::move(left), std::move(right)) {}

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
    if (m_inferred_type != VarType::INT) {
        return false;
    }
    IntVariable* var = dynamic_cast<IntVariable*>(get_var());
    number = var->value();
    return true;
}

bool IndexNode::get_float(dbl_t& number) const {
    if (m_inferred_type != VarType::FLOAT) {
        return false;
    }
    FloatVariable* var = dynamic_cast<FloatVariable*>(get_var());
    number = var->value();
    return true;
}

bool IndexNode::get_bool(bool& value) const {
    if (m_inferred_type != VarType::FLOAT) {
        return false;
    }
    BoolVariable* var = dynamic_cast<BoolVariable*>(get_var());
    value = var->value();
    return true;
}

bool IndexNode::get_str(str_t& text) const {
    if (m_inferred_type != VarType::STRING) {
        return false;
    }
    if (m_left->inferred_type() == VarType::STRING) {
        str_t left;
        i64_t right;
        bool la = m_left->get_str(left);
        bool ra = m_left->get_int(right);
        if (la && ra) {
            text = std::string(1, left[right]);
            return true;
        }
        return false;
    }
    StrVariable* var = dynamic_cast<StrVariable*>(get_var());
    text = var->value();
    return true;
}

AssocArrVariable* IndexNode::get_left_assoc() const {
    if (m_inferred_type == VarType::UNDEFINED) {
        throw std::logic_error("node type wasn't yet inffered, that shall not happen");
    }
    if (m_left->inferred_type() == VarType::STRING) {
        throw std::logic_error("should not be called on index with string variable/literal");
    }
    Variable* left_var = dynamic_cast<VarNode*>(m_left.get())->m_variable_ptr;
    return dynamic_cast<AssocArrVariable*>(left_var);
}

Variable* IndexNode::get_var() const {
    str_t pointer;
    bool pa = m_right->get_str(pointer);
    if (!pa) {
        // TODO: error
    }
    return get_left_assoc()->get_var(pointer);
}

void IndexNode::set_var(std::unique_ptr<Variable>&& variable) const {
    str_t pointer;
    bool pa = m_right->get_str(pointer);
    if (!pa) {
        // TODO: error
    }
    AssocArrVariable* left_assoc = get_left_assoc();
    left_assoc->set_var(pointer, std::move(variable));
}

void IndexNode::infer_type() {
    BinOpExprNode::infer_type();
    if (m_left->type() != NodeType::VAR) { return; }
    VarType left_type = m_left->inferred_type();
    if (left_type == VarType::ASSOC_ARR) {
        str_t pointer;
        bool pa = m_right->get_str(pointer);
        if (pa) {
            Variable* left_var = dynamic_cast<VarNode*>(m_left.get())->m_variable_ptr;
            AssocArrVariable* left_assoc = dynamic_cast<AssocArrVariable*>(left_var);
            m_inferred_type = left_assoc->get_var(pointer)->type();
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

void IndexNode::print_tree(std::ostream& os, [[maybe_unused]] ts_t indent_level) const {
    os << "index" << PARENTH_OPEN;
    Node::print_header(os);
    os << SPACE << PIPE << SPACE;
    m_left->print_tree(os);
    os << BRACKET_OPEN;
    m_right->print_tree(os);
    os << BRACKET_CLOSE << PARENTH_CLOSE;
}
