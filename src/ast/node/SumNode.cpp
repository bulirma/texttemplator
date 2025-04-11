#include "texttemplator/ast/node/SumNode.h"

#include "texttemplator/ast/node/Node.h"


bool SumNode::is_intifiable() const {
    return false;
}

bool SumNode::is_floatifiable() const {
    return false;
}

bool SumNode::is_boolifiable() const {
    return false;
}

bool SumNode::is_stringifiable() const {
    return false;
}

bool SumNode::get_int() const {
    return false;
}

bool SumNode::get_float() const {
    return false;
}

bool SumNode::get_bool() const {
    return false;
}

bool SumNode::get_str() const {
    return false;
}

NodeType SumNode::type() const {
    return NodeType::SUM;
}
