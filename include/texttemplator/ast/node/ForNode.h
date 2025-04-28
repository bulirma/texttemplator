#ifndef _TEXTTEMPLATOR_FOR_NODE_H_
#define _TEXTTEMPLATOR_FOR_NODE_H_


#include <memory>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/ContainerNode.h"
#include "texttemplator/ast/node/ExprNode.h"


class ForNode: public ContainerNode {
private:
    std::unique_ptr<ExprNode> m_init;
    std::unique_ptr<ExprNode> m_condition;
    std::unique_ptr<ExprNode> m_step;

public:
    ForNode(logger_ptr_t logger,
            Position position,
            std::unique_ptr<ExprNode>&& m_init,
            std::unique_ptr<ExprNode>&& m_condition,
            std::unique_ptr<ExprNode>&& m_step);

    virtual bool equal_tree(const Node& other) const override;

    NodeType type() const override;
    void eval(str_t& output) override;
};


#endif // !_TEXTTEMPLATOR_FOR_NODE_H_
