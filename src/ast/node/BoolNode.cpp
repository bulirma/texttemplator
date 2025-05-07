#include "texttemplator/ast/node/BoolNode.h"

#include "texttemplator/ast/node/Node.h"
#include "texttemplator/lexer/TokenTextRepr.h"


BoolNode::BoolNode(logger_ptr_t logger, Position position, bool value): ExprNode(logger, position), m_value(value) {}

bool BoolNode::equal_tree(const Node& other) const {
    if (!ExprNode::equal_tree(other)) { return false; }
    const BoolNode& o = dynamic_cast<const BoolNode&>(other);
    //m_logger->trace("{0} == {1}", static_cast<ts_t>(type()), static_cast<ts_t>(o.type()));
    //m_logger->trace("{0}:{1} == {2}:{3}",
    //                m_position.m_line, m_position.m_column, o.m_position.m_line, o.m_position.m_column);
    return m_value == o.m_value;
}

//bool BoolNode::is_intifiable() const {
//    return false;
//}
//
//bool BoolNode::is_floatifiable() const {
//    return false;
//}
//
//bool BoolNode::is_boolifiable() const {
//    return true;
//}
//
//bool BoolNode::is_stringifiable() const {
//    return false;
//}

bool BoolNode::get_bool(bool& value) const {
    value = m_value;
    return true;
}

void BoolNode::infer_type() {
    m_inferred_type = VarType::BOOL;
}

//VarType BoolNode::expr_type() const {
//    return VarType::INT;
//}

void BoolNode::print_tree(std::ostream& os, [[maybe_unused]] ts_t indent_level) const {
    os << "bool" << PARENTH_OPEN;
    Node::print_header(os);
    os << COLON_CHAR << SPACE << (m_value ? "true" : "false") << PARENTH_CLOSE;
}

NodeType BoolNode::type() const {
    return NodeType::BOOL;
}
