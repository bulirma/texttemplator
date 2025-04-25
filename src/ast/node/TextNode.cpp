#include "texttemplator/ast/node/TextNode.h"
#include "texttemplator/Alias.h"


TextNode::TextNode(logger_ptr_t logger, Position position, const str_t& text): Node(logger, position), m_text(text) {}

void TextNode::trim_left() {
    ts_t start = 0;
    while(start < m_text.size() && std::isspace(static_cast<unsigned char>(m_text[start]))) {
        ++start;
    }
    m_text.erase(0, start);
}

void TextNode::trim_right() {
    ts_t end = m_text.size() - 1;
    while(end >= 0 && std::isspace(static_cast<unsigned char>(m_text[end]))) {
        --end;
    }
    m_text.erase(end);
}

NodeType TextNode::type() const {
    return NodeType::TEXT;
}

void TextNode::eval(str_t& output) {
    output += m_text;
}
