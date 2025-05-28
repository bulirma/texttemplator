#ifndef _TEXTTEMPLATOR_IF_NODE_H_
#define _TEXTTEMPLATOR_IF_NODE_H_


#include <memory>

#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/ContainerNode.h"
#include "texttemplator/ast/node/Node.h"


class IfNode: public ContainerNode {
    friend class Parser;
    friend class ControlDirectiveParser;

private:
    std::unique_ptr<ExprNode> m_condition;
    std::unique_ptr<ContainerNode> m_else;

public:
    IfNode(logger_ptr_t logger, Position position, std::unique_ptr<ExprNode>&& condition);
    IfNode(logger_ptr_t logger, Position position,
           std::unique_ptr<ExprNode>&& condition,
           std::unique_ptr<ContainerNode>&& else_node);

    NodeType type() const override;

    virtual void print_tree(std::ostream& os, ts_t indent_level = 0) const override;

    ValidEvalSubResult eval(str_t& output) override;
};


#endif // !_TEXTTEMPLATOR_IF_NODE_H_
