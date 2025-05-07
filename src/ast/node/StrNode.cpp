#include "texttemplator/ast/node/StrNode.h"

#include "texttemplator/ast/node/Node.h"
#include "texttemplator/lexer/TokenTextRepr.h"


StrNode::StrNode(logger_ptr_t logger, Position position, const str_t& value):
    ExprNode(logger, position), m_value(value) {}

bool StrNode::equal_tree(const Node& other) const {
    if (!ExprNode::equal_tree(other)) { return false; }
    const StrNode& o = dynamic_cast<const StrNode&>(other);
    //m_logger->trace("{0} == {1}", static_cast<ts_t>(type()), static_cast<ts_t>(o.type()));
    //m_logger->trace("{0}:{1} == {2}:{3}",
    //                m_position.m_line, m_position.m_column, o.m_position.m_line, o.m_position.m_column);
    return m_value == o.m_value;
}

//bool StrNode::is_intifiable() const {
//    return false;
//}
//
//bool StrNode::is_floatifiable() const {
//    return false;
//}
//
//bool StrNode::is_boolifiable() const {
//    return false;
//}
//
//bool StrNode::is_stringifiable() const {
//    return true;
//}

bool StrNode::get_str(str_t& text) const {
    text = m_value;
    return false;
}

void StrNode::infer_type() {
    m_inferred_type = VarType::STRING;
}

//VarType StrNode::expr_type() const {
//    return VarType::STRING;
//}

NodeType StrNode::type() const {
    return NodeType::STR;
}

void StrNode::print_tree(std::ostream& os, [[maybe_unused]] ts_t indent_level) const {
    os << "string" << PARENTH_OPEN;
    Node::print_header(os);
    os << COLON_CHAR << SPACE << SINGLE_QUOT_MARK_CHAR << m_value << SINGLE_QUOT_MARK_CHAR << PARENTH_CLOSE;
}

void StrNode::eval(str_t& output) {
    output += m_value;
}
