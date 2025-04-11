#include "texttemplator/ast/node/SubtNode.h"


bool SubtNode::is_intifiable() const {
    return false;
}

bool SubtNode::is_floatifiable() const {
    return false;
}

bool SubtNode::is_boolifiable() const {
    return false;
}

bool SubtNode::is_stringifiable() const {
    return false;
}

bool SubtNode::get_int() const {
    return false;
}

bool SubtNode::get_float() const {
    return false;
}

bool SubtNode::get_bool() const {
    return false;
}

bool SubtNode::get_str() const {
    return false;
}

NodeType SubtNode::type() const {
    return NodeType::SUBT;
}
