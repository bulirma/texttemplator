#ifndef _TEXTTEMPLATOR_NIL_NODE_H_
#define _TEXTTEMPLATOR_NIL_NODE_H_


#include "texttemplator/ast/node/ExprNode.h"


class NilNode: public ExprNode {
private:

public:
    NilNode(logger_ptr_t logger, Position position);

    VarType value_type() const override;

    virtual void print_tree(std::ostream& os, ts_t indent_level = 0) const override;

    NodeType type() const override;
};

#endif // !_TEXTTEMPLATOR_NIL_NODE_H_
