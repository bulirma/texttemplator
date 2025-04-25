#include "texttemplator/ast/node/NilNode.h"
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

NodeType NilNode::type() const {
    return NodeType::NIL;
}

void NilNode::eval(str_t& output) {
    // TODO: error
}
