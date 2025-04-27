#ifndef _TEXTTEMPLATOR_SUBT_NODE_H_
#define _TEXTTEMPLATOR_SUBT_NODE_H_


#include "texttemplator/ast/node/Node.h"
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

    //bool is_boolifiable() const override;
    //bool is_stringifiable() const override;

    bool get_int(i64_t& number) const override;
    bool get_float(dbl_t& number) const override;
    //bool get_bool(bool& value) const override;
    //bool get_str(str_t& text) const override;

    void infer_type() override;
    //VarType expr_type() const override;

    NodeType type() const override;
};


#endif // !_TEXTTEMPLATOR_SUBT_NODE_H_
