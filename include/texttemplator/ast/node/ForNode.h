#ifndef _TEXTTEMPLATOR_FOR_NODE_H_
#define _TEXTTEMPLATOR_FOR_NODE_H_


#include <memory>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/ContainerNode.h"
#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/Node.h"


class ForNode: public ContainerNode {
    friend class ControlDirectiveParser;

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

    NodeType type() const override;

    void print_tree(std::ostream& os, ts_t indent_level = 0) const override;

    ValidEvalSubResult eval(str_t& output) override;
};


#endif // !_TEXTTEMPLATOR_FOR_NODE_H_
