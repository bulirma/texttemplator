#ifndef _TEXTTEMPLATOR_SUBT_NODE_H_
#define _TEXTTEMPLATOR_SUBT_NODE_H_


#include <memory>

#include "texttemplator/ast/node/Node.h"
#include "texttemplator/ast/parser/Parser.h"
#include "texttemplator/ast/node/BinOpExprNode.h"


class SubtNode: public BinOpExprNode {
    friend Parser;

public:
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


#endif // !_TEXTTEMPLATOR_SUBT_NODE_H_
