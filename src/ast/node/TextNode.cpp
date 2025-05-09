#include "texttemplator/ast/node/TextNode.h"

#include "texttemplator/Alias.h"
#include "texttemplator/Util.h"
#include "texttemplator/exception/Message.h"
#include "texttemplator/lexer/TokenTextRepr.h"


TextNode::TextNode(logger_ptr_t logger, Position position, const str_t& text): Node(logger, position), m_text(text) {}

bool TextNode::equal_tree(const Node& other) const {
    if (!Node::equal_tree(other)) { return false; }
    const TextNode& o = dynamic_cast<const TextNode&>(other);
    return m_text == o.m_text;
}

void TextNode::trim_left() {
    ts_t start = 0;
    while(start < m_text.size() && std::isspace(static_cast<unsigned char>(m_text[start]))) {
        ++start;
    }
    m_text.erase(0, start);
}

void TextNode::trim_right() {
    ts_t end = m_text.size();
    while(end > 0 && std::isspace(static_cast<unsigned char>(m_text[end - 1]))) {
        --end;
    }
    m_text.erase(end);
}

NodeType TextNode::type() const {
    return NodeType::TEXT;
}

void TextNode::print_tree(std::ostream& os, ts_t indent_level) const {
    Node::print_indent(os, indent_level);
    os << "text" << PARENTH_OPEN;
    Node::print_header(os);
    os << std::endl;
    Node::print_indent(os, indent_level + 1);
    os << SINGLE_QUOT_MARK_CHAR << str_full_replace(m_text, NEWLINE, NEWLINE_TEXT_REPR) << SINGLE_QUOT_MARK_CHAR;
    os << std::endl;
    Node::print_indent(os, indent_level);
    os << PARENTH_CLOSE;
}

void TextNode::eval(str_t& output) {
    output += m_text;
}
