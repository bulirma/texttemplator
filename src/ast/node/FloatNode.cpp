#include "texttemplator/ast/node/FloatNode.h"

#include <string>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/Node.h"
#include "texttemplator/variable/Variable.h"


FloatNode::FloatNode(logger_ptr_t logger, Position position, dbl_t value):
    ExprNode(logger, position), m_value(value) {}

bool FloatNode::get_float(dbl_t& number) const {
    number = m_value;
    return true;
}

void FloatNode::infer_type() {
    m_inferred_type = VarType::FLOAT;
}

NodeType FloatNode::type() const {
    return NodeType::FLOAT;
}

void FloatNode::print_tree(std::ostream& os, [[maybe_unused]] ts_t indent_level) const {
    os << NodeTypeRepr[static_cast<ts_t>(type())] << PARENTH_OPEN;
    Node::print_header(os);
    os << COLON_CHAR << SPACE << m_value << PARENTH_CLOSE;
}

void FloatNode::eval(str_t& output) {
    output += std::to_string(m_value);
}
