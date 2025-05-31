#ifndef _TEXTTEMPLATOR_BOOL_NODE_H_
#define _TEXTTEMPLATOR_BOOL_NODE_H_


#include "texttemplator/ast/node/ExprNode.h"


class BoolNode: public ExprNode {
private:
    bool m_value;

public:
    BoolNode(logger_ptr_t logger, Position position, bool value);

    bool get_bool(bool& value) const override;

    VarType value_type() const override;

    virtual void print_tree(std::ostream& os, ts_t indent_level = 0) const override;

    NodeType type() const override;
};


#endif // !_TEXTTEMPLATOR_BOOL_NODE_H_
