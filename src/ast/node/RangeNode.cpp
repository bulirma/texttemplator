#include "texttemplator/ast/node/RangeNode.h"

#include <algorithm>
#include <stdexcept>

#include "texttemplator/Alias.h"
#include "texttemplator/exception/Message.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/variable/Variable.h"


RangeNode::RangeNode(logger_ptr_t logger,
                     Position position,
                     std::unique_ptr<ExprNode>&& source,
                     std::unique_ptr<ExprNode>&& begin,
                     std::unique_ptr<ExprNode>&& end):
    ExprNode(logger, position), m_source(std::move(source)), m_begin(std::move(begin)), m_end(std::move(end)) {}

bool RangeNode::equal_tree(const Node& other) const {
    if (!ExprNode::equal_tree(other)) { return false; }
    const RangeNode& o = dynamic_cast<const RangeNode&>(other);
    // node members shall not be null
    return m_source->equal_tree(*o.m_source) && m_begin->equal_tree(*o.m_begin) && m_end->equal_tree(*o.m_end);
}
//bool RangeNode::is_intifiable() const {
//    return false;
//}
//
//bool RangeNode::is_floatifiable() const {
//    return false;
//}
//
//bool RangeNode::is_boolifiable() const {
//    return false;
//}
//
//bool RangeNode::is_stringifiable() const {
//    return false;
//}

bool RangeNode::get_str(str_t& text) const {
    str_t source;
    i64_t begin, end;

    bool sa = m_source->get_str(source);
    if (!sa) { return false; }
    bool ba = m_begin->get_int(begin);
    if (!ba) { return false; }
    if (m_end->inferred_type() == VarType::NIL) {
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

void RangeNode::infer_type() {
    if (m_source == nullptr || m_begin == nullptr || m_end == nullptr) {
        throw std::logic_error("when inferring type, the subnodes have to exist");
    }
    if (m_source->inferred_type() == VarType::UNDEFINED) {
        m_source->infer_type();
    }
    if (m_begin->inferred_type() == VarType::UNDEFINED) {
        m_begin->infer_type();
    }
    if (m_end->inferred_type() == VarType::UNDEFINED) {
        m_end->infer_type();
    }
    if (m_source->inferred_type() != VarType::STRING) {
        return;
    }
    if (m_begin->inferred_type() != VarType::INT) {
        return;
    }
    if (m_end->inferred_type() != VarType::INT || m_end->inferred_type() != VarType::NIL) {
        return;
    }
    m_inferred_type = VarType::STRING;
}

NodeType RangeNode::type() const {
    return NodeType::RANGE;
}

void RangeNode::print_tree(std::ostream& os, ts_t indent_level) const {
    Node::print_indent(os, indent_level);
    os << "range" << PARENTH_OPEN;
    Node::print_header(os);
    os << SPACE << PIPE << SPACE;
    m_source->print_tree(os);
    os << BRACKET_OPEN;
    m_begin->print_tree(os);
    os << COLON_CHAR << SPACE;
    m_end->print_tree(os);
    os << BRACKET_CLOSE << PARENTH_CLOSE;
}
