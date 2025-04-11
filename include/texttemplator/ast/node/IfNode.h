#ifndef _TEXTTEMPLATOR_IF_NODE_H_
#define _TEXTTEMPLATOR_IF_NODE_H_


#include <memory>

#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/ContainerNode.h"


class IfNode: ContainerNode {
protected:
    std::unique_ptr<ExprNode> m_expr;
};


#endif // !_TEXTTEMPLATOR_IF_NODE_H_
