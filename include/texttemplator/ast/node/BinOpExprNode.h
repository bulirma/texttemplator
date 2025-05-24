#ifndef _TEXTTEMPLATOR_BIN_OP_EXPR_NODE_H_
#define _TEXTTEMPLATOR_BIN_OP_EXPR_NODE_H_


#include <memory>
#include <stdexcept>
#include <string>

#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/NodeType.h"
#include "texttemplator/exception/Message.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/variable/Variable.h"


class BinOpExprNode: public ExprNode {
    friend class ExpressionParser;
protected:
    std::unique_ptr<ExprNode> m_left;
    std::unique_ptr<ExprNode> m_right;
public:
    BinOpExprNode(logger_ptr_t logger, Position position):
        ExprNode(logger, position), m_left(nullptr), m_right(nullptr) {}
    BinOpExprNode(logger_ptr_t logger,
                  Position position,
                  std::unique_ptr<ExprNode>&& left,
                  std::unique_ptr<ExprNode>&& right):
        ExprNode(logger, position), m_left(std::move(left)), m_right(std::move(right)) {}

    virtual bool equal_tree(const Node& other) const override {
        if (!ExprNode::equal_tree(other)) { return false; }
        const BinOpExprNode& o = dynamic_cast<const BinOpExprNode&>(other);
        //m_logger->trace("{0} == {1}", static_cast<ts_t>(type()), static_cast<ts_t>(o.type()));
        //m_logger->trace("{0}:{1} == {2}:{3}",
        //                m_position.m_line, m_position.m_column, o.m_position.m_line, o.m_position.m_column);
        if (m_left == nullptr) {
            if (m_right == nullptr) {
                if (o.m_left == nullptr) { 
                    if (o.m_right == nullptr) {
                        return true;
                    }
                    throw std::logic_error(
                        "left and right operands have to be at the same time either null or an instance");
                }
                return false;
            }
            throw std::logic_error("left and right operands have to be at the same time either null or an instance");
        }
        return m_left->equal_tree(*o.m_left) && m_right->equal_tree(*o.m_right);
    }

    virtual void infer_type() override {
        if (m_left == nullptr || m_right == nullptr) {
            throw std::logic_error("when inferring type, the subnodes have to exist");
        }
        if (m_left->inferred_type() == VarType::UNDEFINED) {
            m_left->infer_type();
        }
        if (m_right->inferred_type() == VarType::UNDEFINED) {
            m_right->infer_type();
        }
    }

    virtual void print_tree(std::ostream& os, ts_t indent_level = 0) const override {
        std::string name;
        std::string op;
        switch (type()) {
            case NodeType::SUM:
                name = "sum";
                op = std::string(1, PLUS_CHAR);
                break;
            case NodeType::SUBT:
                name = "subt";
                op = std::string(1, MINUS_CHAR);
                break;
            case NodeType::MULT:
                name = "mult";
                op = std::string(1, STAR_CHAR);
                break;
            case NodeType::DIV:
                name = "div";
                op = std::string(1, SLASH_CHAR);
                break;
            case NodeType::INTDIV:
                name = "intdiv";
                op = INT_DIV_OP;
                break;
            case NodeType::MOD:
                name = "mod";
                op = std::string(1, PERCENT_CHAR);
                break;
            case NodeType::EQ:
                name = "eq";
                op = EQ_OP;
                break;
            case NodeType::NEQ:
                name = "neq";
                op = NEQ_OP;
                break;
            case NodeType::LT:
                name = "lt";
                op = std::string(1, LT_CHAR);
                break;
            case NodeType::LEQ:
                name = "leq";
                op = LEQ_OP;
                break;
            case NodeType::GT:
                name = "gt";
                op = std::string(1, GT_CHAR);
                break;
            case NodeType::GEQ:
                name = "geq";
                op = GEQ_OP;
                break;
            case NodeType::MATCH:
                name = "match";
                op = std::string(1, TILDE_CHAR);
                break;
            case NodeType::NOT_MATCH:
                name = "not_match";
                op = NOT_MATCH_OP;
                break;
            case NodeType::ASSIGN:
                name = "assign";
                op = std::string(1, EQUALITY_MARK_CHAR);
                break;
            default:
                throw std::logic_error("BinOpExprNode cannot have given type.");
        }
        Node::print_indent(os, indent_level);
        os << name << PARENTH_OPEN;
        Node::print_header(os);
        os << COLON_CHAR << SPACE;
        m_left->print_tree(os);
        os << SPACE << op << SPACE;
        m_right->print_tree(os);
        os << PARENTH_CLOSE;
    }

    //bool is_intifiable() const override {
    //    return m_left->is_intifiable() && m_right->is_intifiable();
    //}

    //bool is_floatifiable() const override {
    //    return m_left->is_floatifiable() && m_right->is_floatifiable();
    //}

    //bool is_boolifiable() const override {
    //    return m_left->is_boolifiable() && m_right->is_boolifiable();
    //}

    //bool is_stringifiable() const override {
    //    return m_left->is_stringifiable() && m_right->is_stringifiable();
    //}
};


#endif // !_TEXTTEMPLATOR_BIN_OP_EXPR_NODE_H_
