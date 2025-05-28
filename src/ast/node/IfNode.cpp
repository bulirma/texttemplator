#include "texttemplator/ast/node/IfNode.h"

#include "texttemplator/ast/node/ContainerNode.h"
#include "texttemplator/ast/node/Node.h"
#include "texttemplator/ast/node/NodeType.h"
#include "texttemplator/exception/Message.h"
#include "texttemplator/exception/RuntimeException.h"
#include <ostream>


IfNode::IfNode(logger_ptr_t logger, Position position, std::unique_ptr<ExprNode>&& condition):
    ContainerNode(logger, position), m_condition(std::move(condition)), m_else(nullptr) {}

IfNode::IfNode(logger_ptr_t logger, Position position,
               std::unique_ptr<ExprNode>&& condition,
               std::unique_ptr<ContainerNode>&& else_node): 
    ContainerNode(logger, position), m_condition(std::move(condition)), m_else(std::move(else_node)) {}

NodeType IfNode::type() const {
    return NodeType::IF;
}

void IfNode::print_tree(std::ostream& os, ts_t indent_level) const {
    Node::print_indent(os, indent_level);
    os << NodeTypeRepr[static_cast<ts_t>(type())] << PARENTH_OPEN;
    Node::print_header(os);
    os << SPACE << PARENTH_OPEN;
    m_condition->print_tree(os);
    os << PARENTH_CLOSE << std::endl;
    ContainerNode::print_body_tree(os, indent_level + 1);
    if (m_else != nullptr) {
        Node::print_indent(os, indent_level);
        os << ELSE_SUBNODE_REPR << std::endl;
        m_else->print_tree(os, indent_level + 1);
        os << std::endl;
    }
    Node::print_indent(os, indent_level);
    os << PARENTH_CLOSE;
}

ValidEvalSubResult IfNode::eval(str_t& output) {
    Node::log_begin_eval();
    bool condition;
    bool ca = m_condition->get_bool(condition);
    if (!ca) {
        throw RuntimeException::type_error_value_not_available(m_position);
    }
    if (condition) {
        ValidEvalSubResult result = ContainerNode::eval(output);
        return result;
    } else if (m_else != nullptr) {
        m_else->eval(output);
    }
    return ValidEvalSubResult::FINISHED;
}
