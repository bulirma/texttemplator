#ifndef _TEXTTEMPLATOR_EXPRESSION_PARSER_H_
#define _TEXTTEMPLATOR_EXPRESSION_PARSER_H_


#include <memory>
#include <stack>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/parser/Operator.h"
#include "texttemplator/variable/AssocArrVariable.h"
#include "texttemplator/variable/Memory.h"


using operand_stack_t = std::stack<std::unique_ptr<ExprNode>>;

class ExpressionParser {
private:
    const token_list_t& m_tokens;
    std::shared_ptr<Memory> m_memory;
    logger_ptr_t m_logger;

    void check_variable_type(ExprNode* node);

    const_token_list_it_t search_closing_parethesis(const_token_list_it_t token_it);

    void create_literal_operand_node(operand_stack_t& operands, const Token* token);
    void create_operator_node(operand_stack_t& operands, BinOperator op, Position position);

    bool is_subscript_range(const_token_list_it_t begin, const_token_list_it_t end);
    const_token_list_it_t handle_subscript_operand(operand_stack_t& operands,
                                                   const_token_list_it_t token_it);
    const_token_list_it_t handle_identifier(operand_stack_t& operands,
                                            const_token_list_it_t token_it);
    const_token_list_it_t handle_length_operator(operand_stack_t& operands,
                                                 const_token_list_it_t token_it);

public:
    ExpressionParser(const token_list_t& tokens, std::shared_ptr<Memory> memory, logger_ptr_t logger);

    std::unique_ptr<ExprNode> parse(const_token_list_it_t begin, const_token_list_it_t end);

};


#endif // !_TEXTTEMPLATOR_EXPRESSION_PARSER_H_
