#ifndef _TEXTTEMPLATOR_STR_NODE_H_
#define _TEXTTEMPLATOR_STR_NODE_H_


#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/Node.h"


class StrNode: public ExprNode {
private:
    str_t m_value;

public:
    StrNode(logger_ptr_t logger, Position position, const str_t& value);

    bool get_str(str_t& text) const override;

    VarType value_type() const override;

    NodeType type() const override;

    virtual void print_tree(std::ostream& os, ts_t indent_level = 0) const override;

    ValidEvalSubResult eval(str_t& output) override;
};

#endif // !_TEXTTEMPLATOR_STR_NODE_H_
