#include "texttemplator/ast/node/MatchNode.h"

#include "texttemplator/ast/node/Node.h"


bool MatchNode::is_intifiable() const {
    return false;
}

bool MatchNode::is_floatifiable() const {
    return false;
}

bool MatchNode::is_boolifiable() const {
    return false;
}

bool MatchNode::is_stringifiable() const {
    return false;
}

bool MatchNode::get_int() const {
    return false;
}

bool MatchNode::get_float() const {
    return false;
}

bool MatchNode::get_bool() const {
    return false;
}

bool MatchNode::get_str() const {
    return false;
}

NodeType MatchNode::type() const {
    return NodeType::MATCH;
}
