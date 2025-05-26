#include "texttemplator/ast/node/BoolNode.h"

#include "texttemplator/ast/node/Node.h"
#include "texttemplator/lexer/TokenTextRepr.h"


BoolNode::BoolNode(logger_ptr_t logger, Position position, bool value): ExprNode(logger, position), m_value(value) {}

bool BoolNode::get_bool(bool& value) const {
    value = m_value;
    return true;
}

void BoolNode::infer_type() {
    m_inferred_type = VarType::BOOL;
}

void BoolNode::print_tree(std::ostream& os, [[maybe_unused]] ts_t indent_level) const {
    os << NodeTypeRepr[static_cast<ts_t>(type())] << PARENTH_OPEN;
    Node::print_header(os);
    os << COLON_CHAR << SPACE;
    os << (m_value ? TRUE : FALSE);
    os << PARENTH_CLOSE;
}

NodeType BoolNode::type() const {
    return NodeType::BOOL;
}
