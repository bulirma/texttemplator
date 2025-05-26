#include "texttemplator/ast/node/NilNode.h"
#include "texttemplator/exception/Message.h"
#include "texttemplator/variable/Variable.h"


NilNode::NilNode(logger_ptr_t logger, Position position): ExprNode(logger, position) {}

//bool NilNode::is_intifiable() const {
//    return false;
//}
//
//bool NilNode::is_floatifiable() const {
//    return false;
//}
//
//bool NilNode::is_boolifiable() const {
//    return false;
//}
//
//bool NilNode::is_stringifiable() const {
//    return false;
//}

void NilNode::infer_type() {
    m_inferred_type = VarType::NIL;
}

//VarType NilNode::expr_type() const {
//    return VarType::NIL;
//}

void NilNode::print_tree(std::ostream& os, [[maybe_unused]] ts_t indent_level) const {
    os << NodeTypeRepr[static_cast<ts_t>(type())] << PARENTH_OPEN;
    Node::print_header(os);
    os << PARENTH_CLOSE;
}

NodeType NilNode::type() const {
    return NodeType::NIL;
}
