#ifndef _TEXTTEMPLATOR_NODE_H_
#define _TEXTTEMPLATOR_NODE_H_

#include "texttemplator/Alias.h"


class Node {
public:
    virtual ~Node() {}
};

class ContainerNode: Node {
private:
    node_list_t m_node_list;

public:
    
};


#endif // !_TEXTTEMPLATOR_NODE_H_
