#ifndef _TEXTTEMPLATOR_CONTAINER_NODE_H_
#define _TEXTTEMPLATOR_CONTAINER_NODE_H_


#include "texttemplator/ast/node/Node.h"


class ContainerNode: public Node {
    friend class Parser;
protected:
    node_list_t m_body;

public:
    ContainerNode();
    //ContainerNode();
    
    NodeType type() const override;
};


#endif // !_TEXTTEMPLATOR_CONTAINER_NODE_H_
