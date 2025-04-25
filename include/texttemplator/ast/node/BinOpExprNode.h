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
    BinOpExprNode(logger_ptr_t logger, Position position):
        ExprNode(logger, position), m_left(nullptr), m_right(nullptr) {}
    BinOpExprNode(logger_ptr_t logger,
                  Position position,
                  std::unique_ptr<ExprNode>&& left,
                  std::unique_ptr<ExprNode>&& right):
        ExprNode(logger, position), m_left(std::move(left)), m_right(std::move(right)) {}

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
