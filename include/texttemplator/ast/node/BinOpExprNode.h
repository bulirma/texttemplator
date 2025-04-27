#ifndef _TEXTTEMPLATOR_BIN_OP_EXPR_NODE_H_
#define _TEXTTEMPLATOR_BIN_OP_EXPR_NODE_H_


#include <memory>
#include <stdexcept>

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
