#ifndef _TEXTTEMPLATOR_FLOAT_NODE_H_
#define _TEXTTEMPLATOR_FLOAT_NODE_H_


#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/ExprNode.h"


class FloatNode: public ExprNode {
private:
    dbl_t m_value;

public:
    FloatNode(logger_ptr_t logger, Position position, dbl_t value);

    virtual bool equal_tree(const Node& other) const override;

    //bool is_intifiable() const override;
    //bool is_floatifiable() const override;
    //bool is_boolifiable() const override;
    //bool is_stringifiable() const override;
    
    //bool get_int(i64_t& number) const override;
    bool get_float(dbl_t& number) const override;
    //bool get_bool(bool& value) const override;
    //bool get_str(str_t& text) const override;

    void infer_type() override;
    //VarType expr_type() const override;
    
    NodeType type() const override;

    virtual void print_tree(std::ostream& os, ts_t indent_level = 0) const override;

    void eval(str_t& output) override;
};


#endif // !_TEXTTEMPLATOR_FLOAT_NODE_H_
