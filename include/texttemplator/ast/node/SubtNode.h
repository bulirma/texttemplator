#ifndef _TEXTTEMPLATOR_SUBT_NODE_H_
#define _TEXTTEMPLATOR_SUBT_NODE_H_


#include "texttemplator/ast/parser/Parser.h"
#include "texttemplator/ast/node/BinOpExprNode.h"


class SubtNode: public BinOpExprNode {
    friend Parser;

public:
    SubtNode(logger_ptr_t logger, Position position);

    SubtNode(logger_ptr_t logger,
             Position position,
             std::unique_ptr<ExprNode>&& left,
             std::unique_ptr<ExprNode>&& right);

    bool get_int(i64_t& number) const override;
    bool get_float(dbl_t& number) const override;

    VarType value_type() const override;

    NodeType type() const override;
};


#endif // !_TEXTTEMPLATOR_SUBT_NODE_H_
