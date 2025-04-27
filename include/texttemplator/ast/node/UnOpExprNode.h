#ifndef _TEXTTEMPLATOR_UN_OP_EXPR_NODE_H_
#define _TEXTTEMPLATOR_UN_OP_EXPR_NODE_H_


#include <memory>

#include "texttemplator/ast/node/ExprNode.h"


class UnOpExprNode: public ExprNode {
    friend class ExpressionParser;
protected:
    std::unique_ptr<ExprNode> m_operand;
public:
    UnOpExprNode(logger_ptr_t logger, Position position): ExprNode(logger, position), m_operand(nullptr) {}
    UnOpExprNode(logger_ptr_t logger,
                 Position position,
                 std::unique_ptr<ExprNode>&& operand): ExprNode(logger, position), m_operand(std::move(operand)) {}

    virtual bool equal_tree(const Node& other) const override {
        if (!ExprNode::equal_tree(other)) { return false; }
        const UnOpExprNode& o = dynamic_cast<const UnOpExprNode&>(other);
        //m_logger->trace("{0} == {1}", static_cast<ts_t>(type()), static_cast<ts_t>(o.type()));
        //m_logger->trace("{0}:{1} == {2}:{3}",
        //                m_position.m_line, m_position.m_column, o.m_position.m_line, o.m_position.m_column);
        if (m_operand == nullptr) {
            if (o.m_operand == nullptr) { 
                return true;
            }
            return false;
        }
        return m_operand->equal_tree(*o.m_operand);
    }
};


#endif // !_TEXTTEMPLATOR_UN_OP_EXPR_NODE_H_
