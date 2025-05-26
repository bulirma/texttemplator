#include "texttemplator/ast/node/IntNode.h"

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/Node.h"
#include "texttemplator/exception/Message.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/variable/Variable.h"
#include <string>


IntNode::IntNode(logger_ptr_t logger, Position position, i64_t value): ExprNode(logger, position), m_value(value) {}

bool IntNode::get_int(i64_t& number) const {
    number = m_value;
    return true;
}

bool IntNode::get_float(dbl_t& number) const {
    number = static_cast<dbl_t>(m_value);
    return true;
}

void IntNode::infer_type() {
    m_inferred_type = VarType::INT;
}

NodeType IntNode::type() const {
    return NodeType::INT;
}

void IntNode::print_tree(std::ostream& os, [[maybe_unused]] ts_t indent_level) const {
    os << NodeTypeRepr[static_cast<ts_t>(type())] << PARENTH_OPEN;
    Node::print_header(os);
    os << COLON_CHAR << SPACE << m_value << PARENTH_CLOSE;
}

void IntNode::eval(str_t& output) {
    output += std::to_string(m_value);
}
