#ifndef _TEXTTEMPLATOR_SUM_NODE_H_
#define _TEXTTEMPLATOR_SUM_NODE_H_


#include "texttemplator/ast/node/BinOpExprNode.h"


class SumNode: public BinOpExprNode {

public:
    SumNode(logger_ptr_t logger, Position position);

    SumNode(logger_ptr_t logger,
            Position position,
            std::unique_ptr<ExprNode>&& left,
            std::unique_ptr<ExprNode>&& right);

    bool get_int(i64_t& number) const override;
    bool get_float(dbl_t& number) const override;
    bool get_str(str_t& text) const override;

    VarType value_type() const override;
    
    NodeType type() const override;
};


#endif // !_TEXTTEMPLATOR_SUM_NODE_H_
