#ifndef _TEXTTEMPLATOR_LENGTH_NODE_H_
#define _TEXTTEMPLATOR_LENGTH_NODE_H_


#include <memory>

#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/UnOpExprNode.h"


class LengthNode: public UnOpExprNode {
private:
    std::unique_ptr<ExprNode> m_operand;

public:
    LengthNode(logger_ptr_t logger, Position position, std::unique_ptr<ExprNode>&& operand);

    //bool is_intifiable() const override;
    //bool is_floatifiable() const override;
    //bool is_boolifiable() const override;
    //bool is_stringifiable() const override;

    bool get_int(i64_t& number) const override;
    bool get_float(dbl_t& number) const override;
    bool get_bool(bool& value) const override;
    //bool get_str(str_t& text) const override;

    void infer_type() override;

    NodeType type() const override;
    void eval(str_t& output) override;
};


#endif // !_TEXTTEMPLATOR_LENGTH_NODE_H_
