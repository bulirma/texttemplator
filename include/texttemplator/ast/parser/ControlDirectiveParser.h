#ifndef _TEXTTEMPLATOR_CONTROL_DIRECTIVE_PARSER_H_
#define _TEXTTEMPLATOR_CONTROL_DIRECTIVE_PARSER_H_


#include <memory>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/ContainerNode.h"
#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/parser/ExpressionParser.h"


enum class ControlDirectiveConstruct {
    STATEMENTS,
    IF_HEADER,
    ELSE_IF_HEADER,
    ELSE_HEADER,
    FOR_HEADER
};

struct ControlDirectiveParserResult {
public:
    ControlDirectiveConstruct m_construct;
    bool m_trim_next_text_node_left;
    ContainerNode* m_last_subnode;

    ControlDirectiveParserResult();

    ControlDirectiveParserResult(ControlDirectiveConstruct construct,
                                 bool trim_next_text_node_left,
                                 ContainerNode* last_subnode);
};

class ControlDirectiveParser {
private:
    const token_list_t& m_tokens;
    std::shared_ptr<ExpressionParser> m_expression_parser;
    logger_ptr_t m_logger;

    const_token_list_it_t parse_if_header(node_list_t& container_body, const_token_list_it_t begin, bool inner);
    const_token_list_it_t parse_for_header(node_list_t& container_body, const_token_list_it_t begin, bool inner);

    const_token_list_it_t parse_statements(node_list_t& container_body, const_token_list_it_t begin);


public:
    ControlDirectiveParser(const token_list_t& tokens,
                           std::shared_ptr<ExpressionParser> expression_parser,
                           logger_ptr_t logger);

    ControlDirectiveParserResult parse(node_list_t& container_body, const_token_list_it_t begin);

};

#endif // !_TEXTTEMPLATOR_CONTROL_DIRECTIVE_PARSER_H_
