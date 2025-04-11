#include "texttemplator/ast/node/IndexNode.h"
#include "texttemplator/ast/node/BinOpExprNode.h"


IndexNode::IndexNode(std::unique_ptr<ExprNode>&& left,
                     std::unique_ptr<ExprNode>&& right):
    BinOpExprNode(std::move(left), std::move(right)) {}

bool IndexNode::is_intifiable() const {
    return false;
}

bool IndexNode::is_floatifiable() const {
    return false;
}

bool IndexNode::is_boolifiable() const {
    return false;
}

bool IndexNode::is_stringifiable() const {
    return false;
}

bool IndexNode::get_int() const {
    return false;
}

bool IndexNode::get_float() const {
    return false;
}

bool IndexNode::get_bool() const {
    return false;
}

bool IndexNode::get_str() const {
    return false;
}

NodeType IndexNode::type() const {
    return NodeType::INDEX;
}
