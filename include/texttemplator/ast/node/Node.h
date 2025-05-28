#ifndef _TEXTTEMPLATOR_NODE_H_
#define _TEXTTEMPLATOR_NODE_H_


#include <ostream>

#include "texttemplator/Alias.h"
#include "texttemplator/Position.h"
#include "texttemplator/ast/node/NodeType.h"
#include "texttemplator/exception/Message.h"
#include "texttemplator/lexer/TokenTextRepr.h"


enum class ValidEvalSubResult { FINISHED, BREAK, CONTINUE };

class Node {
protected:
    logger_ptr_t m_logger;
    Position m_position;

    void print_header(std::ostream& os) const {
        os << BRACKET_OPEN << m_position.m_line << COLON_CHAR << m_position.m_column << BRACKET_CLOSE;
    }

    void print_indent(std::ostream& os, ts_t indent_level) const {
        for (ts_t i = 0; i < indent_level; ++i) {
            os << SPACE << SPACE << SPACE << SPACE;
        }
    }

public:
    Node(logger_ptr_t logger, Position position): m_logger(logger), m_position(position) {}
    virtual ~Node() {}

    virtual NodeType type() const = 0;
    inline Position position() const {
        return m_position;
    }

    virtual void print_tree(std::ostream& os, ts_t indent_level = 0) const = 0;

    virtual ValidEvalSubResult eval(str_t& output) = 0;

    inline void log_begin_eval() const {
        if (m_logger != nullptr) {
            m_logger->debug("evaluating {0} node at {1}:{2}",
                            NodeTypeRepr[static_cast<ts_t>(type())] ,m_position.m_line, m_position.m_column);
        }
    }
};


#endif // !_TEXTTEMPLATOR_NODE_H_
