#ifndef _TEXTTEMPLATOR_LENGTH_NODE_H_
#define _TEXTTEMPLATOR_LENGTH_NODE_H_


#include <memory>

#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/UnOpExprNode.h"


class LengthNode: public UnOpExprNode {
public:
    LengthNode(logger_ptr_t logger, Position position, std::unique_ptr<ExprNode>&& operand);

    bool get_int(i64_t& number) const override;

    VarType value_type() const override;

    NodeType type() const override;
};


#endif // !_TEXTTEMPLATOR_LENGTH_NODE_H_
