#ifndef _TEXTTEMPLATOR_EXPRESSION_PARSER_H_
#define _TEXTTEMPLATOR_EXPRESSION_PARSER_H_


#include <memory>
#include <stack>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/variable/AssocArrVariable.h"


class ExpressionParser {
private:
    const token_list_t& m_tokens;
    AssocArrVariable& m_memory;

    void create_literal_operand_node(std::stack<std::unique_ptr<ExprNode>>& operands, const Token* token);
    void create_operator_node(std::stack<std::unique_ptr<ExprNode>>& operands, const Token* token);

    void parse_subscript_index(const_token_list_it_t begin);

    bool is_subscript_range(const_token_list_it_t begin, const_token_list_it_t end);
    const_token_list_it_t handle_subscript_operand(std::stack<std::unique_ptr<ExprNode>>& operands,
                                                   const_token_list_it_t token_it);
    const_token_list_it_t handle_identifier(std::stack<std::unique_ptr<ExprNode>>& operands,
                                            const_token_list_it_t token_it);
    const_token_list_it_t handle_length_operator(std::stack<std::unique_ptr<ExprNode>>& operands,
                                                 const_token_list_it_t token_it);

public:
    ExpressionParser(const token_list_t& tokens, AssocArrVariable& memory);

    std::unique_ptr<ExprNode> parse(const_token_list_it_t begin, const_token_list_it_t end);

};


#endif // !_TEXTTEMPLATOR_EXPRESSION_PARSER_H_
