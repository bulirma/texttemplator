#include "texttemplator/ast/node/RangeNode.h"


RangeNode::RangeNode(std::unique_ptr<ExprNode>&& source,
                     std::unique_ptr<ExprNode>&& begin,
                     std::unique_ptr<ExprNode>&& end):
    m_source(std::move(source)), m_begin(std::move(begin)), m_end(std::move(end)) {}

bool RangeNode::is_intifiable() const {
    return false;
}

bool RangeNode::is_floatifiable() const {
    return false;
}

bool RangeNode::is_boolifiable() const {
    return false;
}

bool RangeNode::is_stringifiable() const {
    return false;
}

bool RangeNode::get_int() const {
    return false;
}

bool RangeNode::get_float() const {
    return false;
}

bool RangeNode::get_bool() const {
    return false;
}

bool RangeNode::get_str() const {
    return false;
}

NodeType RangeNode::type() const {
    return NodeType::RANGE;
}
