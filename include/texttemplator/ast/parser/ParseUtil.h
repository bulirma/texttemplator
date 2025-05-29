#ifndef _TEXTTEMPLATOR_PARSE_UTIL_H_
#define _TEXTTEMPLATOR_PARSE_UTIL_H_


#include "texttemplator/Alias.h"
#include "texttemplator/lexer/TokenType.h"


const_token_list_it_t find_closest_token(const token_list_t& tokens,
                                         const_token_list_it_t begin,
                                         TokenType token_type);

const_token_list_it_t find_closest_token_backwards(const token_list_t& tokens,
                                                   const_token_list_it_t begin,
                                                   TokenType token_type);

const_token_list_it_t ignore_newlines(const token_list_t& tokens, const_token_list_it_t begin);

const_token_list_it_t find_expr_end(const token_list_t& tokens, const_token_list_it_t begin);
const_token_list_it_t find_control_block_end(const token_list_t& tokens, const_token_list_it_t begin);
const_token_list_it_t find_statement_end(const token_list_t& tokens, const_token_list_it_t begin);
const_token_list_it_t find_control_header_end(const token_list_t& tokens, const_token_list_it_t begin);

const_token_list_it_t find_closest_matching_close_parenthesis(const token_list_t& tokens, const_token_list_it_t token_it);

const_token_list_it_t find_closest_matching_close_bracket(const token_list_t& tokens, const_token_list_it_t begin);


#endif // !_TEXTTEMPLATOR_PARSE_UTIL_H_
