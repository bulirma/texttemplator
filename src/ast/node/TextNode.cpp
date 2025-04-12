#include "texttemplator/ast/node/TextNode.h"


TextNode::TextNode(const str_t& text): m_text(text) {}

NodeType TextNode::type() const {
    return NodeType::TEXT;
}
