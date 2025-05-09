#include "texttemplator/ast/node/ForNode.h"
#include "texttemplator/ast/node/AssignmentNode.h"
#include "texttemplator/ast/node/NodeType.h"
#include "texttemplator/exception/Message.h"
#include "texttemplator/lexer/TokenTextRepr.h"


ForNode::ForNode(logger_ptr_t logger,
                 Position position,
                 std::unique_ptr<ExprNode>&& init,
                 std::unique_ptr<ExprNode>&& condition,
                 std::unique_ptr<ExprNode>&& step):
    ContainerNode(logger, position),
    m_init(std::move(init)), m_condition(std::move(condition)), m_step(std::move(step)) {}

bool ForNode::equal_tree(const Node& other) const {
    if (ContainerNode::equal_tree(other)) { return false; }
    const ForNode& o = dynamic_cast<const ForNode&>(other);
    // node members shall not be null
    return m_init->equal_tree(*o.m_init) && m_condition->equal_tree(*o.m_condition) && m_step->equal_tree(*o.m_step);
}

NodeType ForNode::type() const {
    return NodeType::FOR;
}

void ForNode::print_tree(std::ostream& os, ts_t indent_level) const {
    Node::print_indent(os, indent_level);
    os << "for" << PARENTH_OPEN;
    Node::print_header(os);
    os << SPACE << PARENTH_OPEN;
    m_init->print_tree(os);
    os << COMMA_CHAR << SPACE;
    m_condition->print_tree(os);
    os << COMMA_CHAR << SPACE;
    m_step->print_tree(os);
    os << PARENTH_CLOSE << std::endl;
    ContainerNode::print_body_tree(os, indent_level + 1);
    Node::print_indent(os, indent_level);
    os << PARENTH_CLOSE;
}

void ForNode::eval(str_t& output) {
    str_t trash;
    m_init->eval(trash);

    bool condition;
    bool ca = m_condition->get_bool(condition);

    if (!ca) {
        // TODO: error
    }
    
    while (condition) {
        for (auto&& it = m_body.begin(); it != m_body.end(); ++it) {
            str_t node_output;
            it->get()->eval(node_output);
            output += node_output;
        }
        m_step->eval(trash);
        ca = m_condition->get_bool(condition);
        if (!ca) {
            // TODO: error
        }
    }
}
