#include "texttemplator/ast/node/ForNode.h"
#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/ContainerNode.h"



ForNode::ForNode(std::unique_ptr<ExprNode>&& init,
                 std::unique_ptr<ExprNode>&& condition,
                 std::unique_ptr<ExprNode>&& step):
    m_init(std::move(init)), m_condition(std::move(condition)), m_step(std::move(step)) {}

