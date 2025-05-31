#ifndef _TEXTTEMPLATOR_MULT_NODE_H_
#define _TEXTTEMPLATOR_MULT_NODE_H_


#include "texttemplator/ast/parser/Parser.h"
#include "texttemplator/ast/node/BinOpExprNode.h"


class MultNode: public BinOpExprNode {
    friend Parser;

public:
    MultNode(logger_ptr_t logger, Position position);

    MultNode(logger_ptr_t logger,
             Position position,
             std::unique_ptr<ExprNode>&& left,
             std::unique_ptr<ExprNode>&& right);

    bool get_int(i64_t& number) const override;
    bool get_float(dbl_t& number) const override;
    bool get_str(str_t& text) const override;

    VarType value_type() const override;

    NodeType type() const override;
};


#endif // !_TEXTTEMPLATOR_MULT_NODE_H_
