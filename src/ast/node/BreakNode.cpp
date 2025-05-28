#include "texttemplator/ast/node/BreakNode.h"

#include "texttemplator/exception/Message.h"


BreakNode::BreakNode(logger_ptr_t logger, Position position): Node(logger, position) {}

NodeType BreakNode::type() const {
    return NodeType::BREAK;
}

void BreakNode::print_tree(std::ostream& os, ts_t indent_level) const {
    Node::print_indent(os, indent_level);
    os << NodeTypeRepr[static_cast<ts_t>(type())] << PARENTH_OPEN;
    Node::print_header(os);
    os << PARENTH_CLOSE << std::endl;
}

ValidEvalSubResult BreakNode::eval([[maybe_unused]] str_t& output) {
    return ValidEvalSubResult::BREAK;
}
