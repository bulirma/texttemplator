#ifndef _TEXTTEMPLATOR_PARSER_H_
#define _TEXTTEMPLATOR_PARSER_H_


#include <memory>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/parser/ExpressionParser.h"
#include "texttemplator/ast/node/ContainerNode.h"
#include "texttemplator/variable/AssocArrVariable.h"
#include "texttemplator/variable/Memory.h"


class Parser {
private:
    const token_list_t& m_tokens;
    std::shared_ptr<Memory> m_memory;
    ExpressionParser m_expression_parser;
    logger_ptr_t m_logger;

    const_token_list_it_t parse_container(node_list_t& container, const_token_list_it_t begin,
                                          bool trim_next_text_node_left = false);
    const_token_list_it_t parse_statements(node_list_t& container, const_token_list_it_t begin, bool is_control);
    const_token_list_it_t parse_for(node_list_t& container, const_token_list_it_t begin, bool is_control);
    const_token_list_it_t parse_if(node_list_t& container, const_token_list_it_t begin, bool is_control);
    const_token_list_it_t parse_else();

public:
    Parser(const token_list_t& tokens, std::shared_ptr<Memory> memory, logger_ptr_t logger);

    ContainerNode parse();
};

#endif // !_TEXTTEMPLATOR_PARSER_H_
