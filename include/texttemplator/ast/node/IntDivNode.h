#ifndef _TEXTTEMPLATOR_INT_DIV_NODE_H_
#define _TEXTTEMPLATOR_INT_DIV_NODE_H_


#include "texttemplator/ast/parser/Parser.h"
#include "texttemplator/ast/node/BinOpExprNode.h"


class IntDivNode: public BinOpExprNode {
    friend Parser;

public:
    IntDivNode(logger_ptr_t logger, Position position);

    IntDivNode(logger_ptr_t logger,
               Position position,
               std::unique_ptr<ExprNode>&& left,
               std::unique_ptr<ExprNode>&& right);
    
    bool get_int(i64_t& number) const override;

    VarType value_type() const override;

    NodeType type() const override;
};


#endif // !_TEXTTEMPLATOR_INT_DIV_NODE_H_
