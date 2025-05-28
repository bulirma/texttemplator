#include "texttemplator/ast/node/ContainerNode.h"
#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/Node.h"
#include "texttemplator/ast/node/NodeType.h"
#include "texttemplator/exception/Message.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include <ostream>


ContainerNode::ContainerNode(logger_ptr_t logger, Position position): Node(logger, position), m_body() {}

NodeType ContainerNode::type() const {
    return NodeType::CONTAINER;
}

void ContainerNode::print_body_tree(std::ostream& os, ts_t indent_level) const {
    for (auto& child: m_body) {
        if (is_expr_node(child->type())) {
            Node::print_indent(os, indent_level);
        }
        child->print_tree(os, indent_level);
        os << COMMA_CHAR << std::endl;
    }
}

void ContainerNode::print_tree(std::ostream& os, ts_t indent_level) const {
    Node::print_indent(os, indent_level);
    os << NodeTypeRepr[static_cast<ts_t>(type())] << PARENTH_OPEN;
    Node::print_header(os);
    os << std::endl;
    print_body_tree(os, indent_level + 1);
    Node::print_indent(os, indent_level);
    os << PARENTH_CLOSE;
}

ValidEvalSubResult ContainerNode::eval(str_t& output) {
    if (type() == NodeType::CONTAINER) {
        Node::log_begin_eval();
    }
    for (auto&& it = m_body.begin(); it != m_body.end(); ++it) {
        if (is_expr_node(it->get()->type())) {
            ExprNode* node = dynamic_cast<ExprNode*>(it->get());
            if (node->is_silent()) {
                if (node->type() == NodeType::ASSIGN) {
                    str_t trash;
                    node->eval(trash);
                }
                continue;
            }
        }
        str_t node_output;
        ValidEvalSubResult result = it->get()->eval(node_output);
        output += node_output;
        if (result != ValidEvalSubResult::FINISHED) {
            return result;
        }
    }
    return ValidEvalSubResult::FINISHED;
}
