#include "texttemplator/ast/node/StrNode.h"

#include "texttemplator/ast/node/Node.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/variable/Variable.h"


StrNode::StrNode(logger_ptr_t logger, Position position, const str_t& value):
    ExprNode(logger, position), m_value(value) {}

bool StrNode::get_str(str_t& text) const {
    text = m_value;
    return true;
}

VarType StrNode::value_type() const {
    return VarType::STRING;
}

NodeType StrNode::type() const {
    return NodeType::STR;
}

void StrNode::print_tree(std::ostream& os, [[maybe_unused]] ts_t indent_level) const {
    os << NodeTypeRepr[static_cast<ts_t>(type())] << PARENTH_OPEN;
    Node::print_header(os);
    os << COLON_CHAR << SPACE << SINGLE_QUOT_MARK_CHAR << m_value << SINGLE_QUOT_MARK_CHAR << PARENTH_CLOSE;
}

ValidEvalSubResult StrNode::eval(str_t& output) {
    output += m_value;
    return ValidEvalSubResult::FINISHED;
}
