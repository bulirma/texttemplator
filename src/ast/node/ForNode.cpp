#include "texttemplator/ast/node/ForNode.h"

#include "texttemplator/ast/node/Node.h"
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

NodeType ForNode::type() const {
    return NodeType::FOR;
}

void ForNode::print_tree(std::ostream& os, ts_t indent_level) const {
    Node::print_indent(os, indent_level);
    os << NodeTypeRepr[static_cast<ts_t>(type())] << PARENTH_OPEN;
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

ValidEvalSubResult ForNode::eval(str_t& output) {
    Node::log_begin_eval();
    str_t trash;
    if (m_init != nullptr) {
        m_init->eval(trash);
    }

    bool condition;
    bool ca = m_condition->get_bool(condition);

    if (!ca) {
        throw RuntimeException::type_error_value_not_available(m_position);
    }
    
    while (condition) {
        ValidEvalSubResult result = ContainerNode::eval(output);
        if (result == ValidEvalSubResult::BREAK) {
            break;
        }
        if (m_init != nullptr) {
            m_step->eval(trash);
        }
        ca = m_condition->get_bool(condition);
        if (!ca) {
            throw RuntimeException::type_error_value_not_available(m_position);
        }
    }

    return ValidEvalSubResult::FINISHED;
}
