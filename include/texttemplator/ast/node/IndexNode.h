#ifndef _TEXTTEMPLATOR_INDEX_NODE_H_
#define _TEXTTEMPLATOR_INDEX_NODE_H_


#include <memory>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/BinOpExprNode.h"
#include "texttemplator/variable/AssocArrVariable.h"
#include "texttemplator/variable/Memory.h"


class IndexNode: public BinOpExprNode {
    friend class AssignmentNode;
private:
    std::shared_ptr<Memory> m_memory;

    //AssocArrVariable* m_memory;
    //Variable* m_variable_ptr;
    AssocArrVariable* get_left_assoc() const;

public:
    //IndexNode(AssocArrVariable* memory,
    //          std::unique_ptr<ExprNode>&& left,
    //          std::unique_ptr<ExprNode>&& right);
    IndexNode(logger_ptr_t logger,
              Position position,
              std::shared_ptr<Memory> memory,
              std::unique_ptr<ExprNode>&& left,
              std::unique_ptr<ExprNode>&& right);

    //bool is_intifiable() const override;
    //bool is_floatifiable() const override;
    //bool is_boolifiable() const override;
    //bool is_stringifiable() const override;

    bool get_int(i64_t& number) const override;
    bool get_float(dbl_t& number) const override;
    bool get_bool(bool& value) const override;
    bool get_str(str_t& text) const override;

    ts_t get_var_id() const;

    void infer_type() override;

    NodeType type() const override;

    virtual void print_tree(std::ostream& os, ts_t indent_level = 0) const override;
};


#endif // !_TEXTTEMPLATOR_INDEX_NODE_H_
