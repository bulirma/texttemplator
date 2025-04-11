#include "texttemplator/ast/node/NilNode.h"


bool NilNode::is_intifiable() const {
    return false;
}

bool NilNode::is_floatifiable() const {
    return false;
}

bool NilNode::is_boolifiable() const {
    return false;
}

bool NilNode::is_stringifiable() const {
    return false;
}

bool NilNode::get_int() const {
    return false;
}

bool NilNode::get_float() const {
    return false;
}

bool NilNode::get_bool() const {
    return false;
}

bool NilNode::get_str() const {
    return false;
}

NodeType NilNode::type() const {
    return NodeType::NIL;
}
