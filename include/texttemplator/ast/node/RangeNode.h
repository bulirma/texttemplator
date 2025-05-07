#ifndef _TEXTTEMPLATOR_RANGE_NODE_H_
#define _TEXTTEMPLATOR_RANGE_NODE_H_


#include <memory>

#include "texttemplator/ast/node/Node.h"
#include "texttemplator/ast/node/ExprNode.h"


class RangeNode: public ExprNode {
private:
    std::unique_ptr<ExprNode> m_source;
    std::unique_ptr<ExprNode> m_begin;
    std::unique_ptr<ExprNode> m_end;

public:
    RangeNode(logger_ptr_t logger,
              Position position,
              std::unique_ptr<ExprNode>&& source,
              std::unique_ptr<ExprNode>&& begin,
              std::unique_ptr<ExprNode>&& end);

    virtual bool equal_tree(const Node& other) const override;

    //bool is_intifiable() const override;
    //bool is_floatifiable() const override;
    //bool is_boolifiable() const override;
    //bool is_stringifiable() const override;
    
    bool get_str(str_t& text) const override;

    void infer_type() override;

    NodeType type() const override;

    virtual void print_tree(std::ostream& os, ts_t indent_level = 0) const override;
};


#endif // !_TEXTTEMPLATOR_RANGE_NODE_H_
