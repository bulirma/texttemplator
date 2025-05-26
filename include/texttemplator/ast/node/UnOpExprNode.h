#ifndef _TEXTTEMPLATOR_UN_OP_EXPR_NODE_H_
#define _TEXTTEMPLATOR_UN_OP_EXPR_NODE_H_


#include <memory>

#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/lexer/TokenTextRepr.h"


class UnOpExprNode: public ExprNode {
    friend class ExpressionParser;
protected:
    std::unique_ptr<ExprNode> m_operand;
public:
    UnOpExprNode(logger_ptr_t logger, Position position): ExprNode(logger, position), m_operand(nullptr) {}
    UnOpExprNode(logger_ptr_t logger,
                 Position position,
                 std::unique_ptr<ExprNode>&& operand): ExprNode(logger, position), m_operand(std::move(operand)) {}

    virtual void infer_type() override {
        if (m_operand == nullptr) {
            throw std::logic_error("when inferring type, the subnodes have to exist");
        }
        if (m_operand->inferred_type() == VarType::UNDEFINED) {
            m_operand->infer_type();
        }
    }

    virtual void print_tree(std::ostream& os, ts_t indent_level = 0) const override {
        std::string op;
        switch (type()) {
            case NodeType::LENGTH:
                op = std::string(1, HASH_CHAR);
                break;
            case NodeType::NOT:
                op = NOT_OP;
                break;
            default:
                throw std::logic_error("UnOpExprNode cannot have given type.");
        }
        Node::print_indent(os, indent_level);
        os << NodeTypeRepr[static_cast<ts_t>(type())] << PARENTH_OPEN;
        Node::print_header(os);
        os << COLON_CHAR << SPACE;
        m_operand->print_tree(os);
        os << PARENTH_CLOSE;
    }
};


#endif // !_TEXTTEMPLATOR_UN_OP_EXPR_NODE_H_
