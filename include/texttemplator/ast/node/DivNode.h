#ifndef _TEXTTEMPLATOR_DIV_NODE_H_
#define _TEXTTEMPLATOR_DIV_NODE_H_


#include "texttemplator/ast/parser/Parser.h"
#include "texttemplator/ast/node/BinOpExprNode.h"


class DivNode: public BinOpExprNode {
    friend Parser;

public:
    DivNode(logger_ptr_t logger, Position position);

    DivNode(logger_ptr_t logger,
            Position position,
            std::unique_ptr<ExprNode>&& left,
            std::unique_ptr<ExprNode>&& right);
    
    bool get_int(i64_t& number) const override;
    bool get_float(dbl_t& number) const override;

    VarType value_type() const override;

    NodeType type() const override;
};


#endif // !_TEXTTEMPLATOR_DIV_NODE_H_
