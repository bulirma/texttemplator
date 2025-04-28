#ifndef _TEXTTEMPLATOR_LESS_EQUAL_NODE_H_
#define _TEXTTEMPLATOR_LESS_EQUAL_NODE_H_


#include "texttemplator/ast/node/Node.h"
#include "texttemplator/ast/parser/Parser.h"
#include "texttemplator/ast/node/BinOpExprNode.h"


class LessEqualNode: public BinOpExprNode {
    friend Parser;

public:
    LessEqualNode(logger_ptr_t logger, Position position);

    LessEqualNode(logger_ptr_t logger,
                  Position position,
                  std::unique_ptr<ExprNode>&& left,
                  std::unique_ptr<ExprNode>&& right);

    //bool is_intifiable() const override;
    //bool is_floatifiable() const override;
    //bool is_boolifiable() const override;
    //bool is_stringifiable() const override;

    //bool get_int(i64_t& number) const override;
    //bool get_float(dbl_t& number) const override;
    bool get_bool(bool& value) const override;
    //bool get_str(str_t& text) const override;

    void infer_type() override;

    NodeType type() const override;
    void eval(str_t& output) override;
};


#endif // !_TEXTTEMPLATOR_LESS_EQUAL_NODE_H_
