#include "texttemplator/ast/node/FloatNode.h"

#include <string>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/Node.h"
#include "texttemplator/variable/Variable.h"


FloatNode::FloatNode(logger_ptr_t logger, Position position, dbl_t value):
    ExprNode(logger, position), m_value(value) {}

bool FloatNode::equal_tree(const Node& other) const {
    if (!ExprNode::equal_tree(other)) { return false; }
    const FloatNode& o = dynamic_cast<const FloatNode&>(other);
    //m_logger->trace("{0} == {1}", static_cast<ts_t>(type()), static_cast<ts_t>(o.type()));
    //m_logger->trace("{0}:{1} == {2}:{3}",
    //                m_position.m_line, m_position.m_column, o.m_position.m_line, o.m_position.m_column);
    return fabs(m_value - o.m_value) < std::numeric_limits<dbl_t>::epsilon();
}

//bool FloatNode::is_intifiable() const {
//    return false;
//}
//
//bool FloatNode::is_floatifiable() const {
//    return true;
//}
//
//bool FloatNode::is_boolifiable() const {
//    return true;
//}
//
//bool FloatNode::is_stringifiable() const {
//    return true;
//}

bool FloatNode::get_float(dbl_t& number) const {
    number = m_value;
    return true;
}

void FloatNode::infer_type() {
    m_inferred_type = VarType::FLOAT;
}

//VarType FloatNode::expr_type() const {
//    return VarType::FLOAT;
//}

NodeType FloatNode::type() const {
    return NodeType::FLOAT;
}

void FloatNode::print_tree(std::ostream& os, [[maybe_unused]] ts_t indent_level) const {
    os << "float" << PARENTH_OPEN;
    Node::print_header(os);
    os << COLON_CHAR << SPACE << m_value << PARENTH_CLOSE;
}

void FloatNode::eval(str_t& output) {
    output += std::to_string(m_value);
}
