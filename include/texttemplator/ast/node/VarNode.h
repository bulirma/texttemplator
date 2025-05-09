#ifndef _TEXTTEMPLATOR_VAR_NODE_H_
#define _TEXTTEMPLATOR_VAR_NODE_H_


#include <memory>

#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/variable/Memory.h"
#include "texttemplator/variable/Variable.h"


class VarNode: public ExprNode {
    friend class AssignmentNode;
    friend class IndexNode;
    //friend class RangeNode;
    friend class ExpressionParser;

private:
    std::shared_ptr<Memory> m_memory;
    ts_t m_var_id;

public:
    VarNode(logger_ptr_t logger, Position position, std::shared_ptr<Memory> memory, ts_t var_id);

    inline ts_t var_id() const {
        return m_var_id;
    }

    virtual bool equal_tree(const Node& other) const override;

    //bool is_intifiable() const override;
    //bool is_floatifiable() const override;
    //bool is_boolifiable() const override;
    //bool is_stringifiable() const override;
    
    bool get_int(i64_t& number) const override;
    bool get_float(dbl_t& number) const override;
    bool get_bool(bool& value) const override;
    bool get_str(str_t& text) const override;

    Variable* get_var() const;

    void infer_type() override;
    //VarType expr_type() const override;
    
    NodeType type() const override;

    virtual void print_tree(std::ostream& os, ts_t indent_level = 0) const override;

    void eval(str_t& output) override;
};


#endif // !_TEXTTEMPLATOR_VAR_NODE_H_
