#ifndef _TEXTTEMPLATOR_FOR_NODE_H_
#define _TEXTTEMPLATOR_FOR_NODE_H_


#include <memory>

#include "texttemplator/ast/node/ContainerNode.h"
#include "texttemplator/ast/node/ExprNode.h"


class ForNode: public ContainerNode {
private:
    std::unique_ptr<ExprNode> m_init;
    std::unique_ptr<ExprNode> m_condition;
    std::unique_ptr<ExprNode> m_step;

public:
    ForNode(std::unique_ptr<ExprNode>&& m_init,
            std::unique_ptr<ExprNode>&& m_condition,
            std::unique_ptr<ExprNode>&& m_step);

    NodeType type() const override;
};


#endif // !_TEXTTEMPLATOR_FOR_NODE_H_
