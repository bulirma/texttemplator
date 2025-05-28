#include "texttemplator/ast/node/ContinueNode.h"

#include "texttemplator/exception/Message.h"


ContinueNode::ContinueNode(logger_ptr_t logger, Position position): Node(logger, position) {}

NodeType ContinueNode::type() const {
    return NodeType::CONTINUE;
}

void ContinueNode::print_tree(std::ostream& os, ts_t indent_level) const {
    Node::print_indent(os, indent_level);
    os << NodeTypeRepr[static_cast<ts_t>(type())] << PARENTH_OPEN;
    Node::print_header(os);
    os << PARENTH_CLOSE << std::endl;
}

ValidEvalSubResult ContinueNode::eval([[maybe_unused]] str_t& output) {
    return ValidEvalSubResult::CONTINUE;
}
