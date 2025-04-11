#ifndef _TEXTTEMPLATOR_RANGE_NODE_H_
#define _TEXTTEMPLATOR_RANGE_NODE_H_


#include <memory>

#include "texttemplator/ast/node/Node.h"
#include "texttemplator/ast/node/ExprNode.h"

class ExpressionParser;

class RangeNode: public ExprNode {
    friend ExpressionParser;

private:
    std::unique_ptr<ExprNode> m_source;
    std::unique_ptr<ExprNode> m_begin;
    std::unique_ptr<ExprNode> m_end;

public:
    RangeNode(std::unique_ptr<ExprNode>&& source,
              std::unique_ptr<ExprNode>&& begin,
              std::unique_ptr<ExprNode>&& end);

    bool is_intifiable() const override;
    bool is_floatifiable() const override;
    bool is_boolifiable() const override;
    bool is_stringifiable() const override;
    bool get_int() const override;
    bool get_float() const override;
    bool get_bool() const override;
    bool get_str() const override;

    NodeType type() const override;
};


#endif // !_TEXTTEMPLATOR_RANGE_NODE_H_
