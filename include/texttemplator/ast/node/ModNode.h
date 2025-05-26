#ifndef _TEXTTEMPLATOR_MOD_NODE_H_
#define _TEXTTEMPLATOR_MOD_NODE_H_


#include "texttemplator/ast/node/Node.h"
#include "texttemplator/ast/parser/Parser.h"
#include "texttemplator/ast/node/BinOpExprNode.h"


class ModNode: public BinOpExprNode {
    friend Parser;

public:
    ModNode(logger_ptr_t logger, Position position);

    ModNode(logger_ptr_t logger,
            Position position,
            std::unique_ptr<ExprNode>&& left,
            std::unique_ptr<ExprNode>&& right);

    bool get_int(i64_t& number) const override;

    void infer_type() override;

    NodeType type() const override;
};


#endif // !_TEXTTEMPLATOR_MOD_NODE_H_
