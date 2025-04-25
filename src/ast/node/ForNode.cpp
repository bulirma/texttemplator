#include "texttemplator/ast/node/ForNode.h"


ForNode::ForNode(logger_ptr_t logger,
                 Position position,
                 std::unique_ptr<ExprNode>&& init,
                 std::unique_ptr<ExprNode>&& condition,
                 std::unique_ptr<ExprNode>&& step):
    ContainerNode(logger, position), m_init(std::move(init)), m_condition(std::move(condition)), m_step(std::move(step)) {}

NodeType ForNode::type() const {
    return NodeType::FOR;
}

void ForNode::eval(str_t& output) {
    str_t trash;
    m_init->eval(trash);

    bool condition;
    bool ca = m_condition->get_bool(condition);

    if (!ca) {
        // TODO: error
    }
    
    while (condition) {
        for (auto&& it = m_body.begin(); it != m_body.end(); ++it) {
            str_t node_output;
            it->get()->eval(node_output);
            output += node_output;
        }
        m_step->eval(trash);
        ca = m_condition->get_bool(condition);
        if (!ca) {
            // TODO: error
        }
    }
}
