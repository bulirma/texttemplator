#ifndef _TEXTTEMPLATOR_BIN_OP_EXPR_NODE_H_
#define _TEXTTEMPLATOR_BIN_OP_EXPR_NODE_H_


#include <memory>

#include "texttemplator/ast/node/ExprNode.h"


class BinOpExprNode: public ExprNode {
    friend class ExpressionParser;
protected:
    std::unique_ptr<ExprNode> m_left;
    std::unique_ptr<ExprNode> m_right;
public:
    BinOpExprNode(): m_left(nullptr), m_right(nullptr) {}
    BinOpExprNode(std::unique_ptr<ExprNode>&& left,
                  std::unique_ptr<ExprNode>&& right):
        m_left(std::move(left)), m_right(std::move(right)) {}
};


#endif // !_TEXTTEMPLATOR_BIN_OP_EXPR_NODE_H_
