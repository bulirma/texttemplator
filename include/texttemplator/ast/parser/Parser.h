#ifndef _TEXTTEMPLATOR_PARSER_H_
#define _TEXTTEMPLATOR_PARSER_H_


#include <stack>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/parser/ExpressionParser.h"
#include "texttemplator/ast/node/ContainerNode.h"
#include "texttemplator/lexer/TokenType.h"
#include "texttemplator/variable/AssocArrVariable.h"


using container_stack_t = std::stack<std::unique_ptr<ContainerNode>>;

class Parser {
private:
    const token_list_t& m_tokens;
    AssocArrVariable& m_memory;
    ExpressionParser m_expression_parser;

    void parse_container(container_stack_t& containers, const_token_list_it_t token_it);
    void parse_for_header();
    void parse_if_header();
    void parse_body();

public:
    Parser(const token_list_t& tokens, AssocArrVariable& memory);

    static const_token_list_it_t find_block_end(const token_list_t& tokens,
                                                const_token_list_it_t begin,
                                                TokenType token_type);

    void parse();

};

#endif // !_TEXTTEMPLATOR_PARSER_H_
