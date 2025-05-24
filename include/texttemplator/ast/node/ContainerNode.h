#ifndef _TEXTTEMPLATOR_CONTAINER_NODE_H_
#define _TEXTTEMPLATOR_CONTAINER_NODE_H_


#include "texttemplator/ast/node/Node.h"


class ContainerNode: public Node {
    friend class Parser;
    friend class ControlDirectiveParser;
protected:
    node_list_t m_body;

    void print_body_tree(std::ostream& os, ts_t indent_level) const;

public:
    ContainerNode(logger_ptr_t logger, Position position);

    virtual bool equal_tree(const Node& other) const override;
    
    NodeType type() const override;

    virtual void print_tree(std::ostream& os, ts_t indent_level = 0) const override;

    void eval(str_t& output) override;
};


#endif // !_TEXTTEMPLATOR_CONTAINER_NODE_H_
