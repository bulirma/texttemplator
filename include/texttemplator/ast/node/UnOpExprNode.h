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
};


#endif // !_TEXTTEMPLATOR_UN_OP_EXPR_NODE_H_
