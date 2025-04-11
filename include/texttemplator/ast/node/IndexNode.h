#ifndef _TEXTTEMPLATOR_INDEX_NODE_H_
#define _TEXTTEMPLATOR_INDEX_NODE_H_


#include "texttemplator/ast/node/Node.h"
#include "texttemplator/ast/node/BinOpExprNode.h"


class IndexNode: public BinOpExprNode {

public:
    IndexNode(std::unique_ptr<ExprNode>&& left,
              std::unique_ptr<ExprNode>&& right);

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


#endif // !_TEXTTEMPLATOR_INDEX_NODE_H_
