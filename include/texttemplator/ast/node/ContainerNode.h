#ifndef _TEXTTEMPLATOR_CONTAINER_NODE_H_
#define _TEXTTEMPLATOR_CONTAINER_NODE_H_


#include "texttemplator/ast/node/Node.h"


class ContainerNode: public Node {
    friend class Parser;
protected:
    node_list_t m_body;

public:
    ContainerNode(logger_ptr_t logger, Position position);
    //ContainerNode();
    virtual bool equal_tree(const Node& other) const override;
    
    NodeType type() const override;
    void eval(str_t& output) override;
};


#endif // !_TEXTTEMPLATOR_CONTAINER_NODE_H_
