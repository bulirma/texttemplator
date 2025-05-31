#include "texttemplator/ast/node/RangeNode.h"

#include <algorithm>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/IndexNode.h"
#include "texttemplator/exception/Message.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/variable/Variable.h"


RangeNode::RangeNode(logger_ptr_t logger,
                     Position position,
                     std::unique_ptr<ExprNode>&& source,
                     std::unique_ptr<ExprNode>&& begin,
                     std::unique_ptr<ExprNode>&& end):
    ExprNode(logger, position), m_source(std::move(source)), m_begin(std::move(begin)), m_end(std::move(end)) {}

bool RangeNode::get_str(str_t& text) const {
    if (m_source->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_source.get())->init();
    }
    if (m_begin->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_begin.get())->init();
    }
    if (m_end->type() == NodeType::INDEX) {
        dynamic_cast<IndexNode*>(m_end.get())->init();
    }
    str_t source;
    i64_t begin, end;

    bool sa = m_source->get_str(source);
    if (!sa) { return false; }
    bool ba = m_begin->get_int(begin);
    if (!ba) { return false; }
    if (m_end->value_type() == VarType::NIL) {
        end = source.size();
    } else {
        bool ea = m_end->get_int(end);
        if (!ea) { return false; }
    }

    if (begin == end) {
        text = "";
        return true;
    }

    ts_t l = source.size();
    if (begin < 0) {
        begin = l + begin % l;
    }
    if (end < 0) {
        end = l + end % l;
    }
    if (begin < end) {
        text = source.substr(begin, end - begin);
        return true;
    }
    text = source.substr(end, begin - end);
    std::reverse(text.begin(), text.end());
    return true;
}

VarType RangeNode::value_type() const {
    VarType source_type = m_source->value_type();
    VarType begin_type = m_begin->value_type();
    VarType end_type = m_end->value_type();
    if (source_type != VarType::STRING) {
        throw RuntimeException::type_error_invalid_expression(m_position);
    }
    if (begin_type != VarType::INT) {
        throw RuntimeException::type_error_invalid_expression(m_position);
    }
    if (end_type != VarType::INT && end_type != VarType::NIL) {
        throw RuntimeException::type_error_invalid_expression(m_position);
    }
    return VarType::STRING;
}

NodeType RangeNode::type() const {
    return NodeType::RANGE;
}

void RangeNode::print_tree(std::ostream& os, ts_t indent_level) const {
    Node::print_indent(os, indent_level);
    os << NodeTypeRepr[static_cast<ts_t>(type())] << PARENTH_OPEN;
    Node::print_header(os);
    os << SPACE << PIPE << SPACE;
    m_source->print_tree(os);
    os << BRACKET_OPEN;
    m_begin->print_tree(os);
    os << COLON_CHAR << SPACE;
    m_end->print_tree(os);
    os << BRACKET_CLOSE << PARENTH_CLOSE;
}
