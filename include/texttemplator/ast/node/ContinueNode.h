#ifndef _TEXTTEMPLATOR_CONTINUE_NODE_H_
#define _TEXTTEMPLATOR_CONTINUE_NODE_H_


#include "texttemplator/ast/node/Node.h"


class ContinueNode: public Node {
public:
    ContinueNode(logger_ptr_t logger, Position position);
    
    NodeType type() const override;

    virtual void print_tree(std::ostream& os, ts_t indent_level = 0) const override;

    ValidEvalSubResult eval(str_t& output) override;
};


#endif // !_TEXTTEMPLATOR_CONTINUE_NODE_H_
