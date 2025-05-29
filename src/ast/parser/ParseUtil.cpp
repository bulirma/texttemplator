#include "texttemplator/ast/parser/ParseUtil.h"

#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"


const_token_list_it_t find_closest_token(const token_list_t& tokens,
                                         const_token_list_it_t begin,
                                         TokenType token_type) {
    for (auto it = begin; it != tokens.end(); ++it) {
        if (it->get()->type() == token_type) {
            return it;
        }
    }
    return tokens.end();
}

const_token_list_it_t find_closest_token_backwards(const token_list_t& tokens,
                                                   const_token_list_it_t begin,
                                                   TokenType token_type) {
    for (auto it = begin; it != tokens.begin(); --it) {
        if (it->get()->type() == token_type) {
            return it;
        }
    }
    return tokens.end();
}

const_token_list_it_t ignore_newlines(const token_list_t& tokens, const_token_list_it_t begin) {
    for (auto it = begin; it != tokens.end(); ++it) {
        TokenType type = it->get()->type();
        if (type != TokenType::NEWLINE && type != TokenType::COMMENT_LINE) {
            return it;
        }
    }
    return tokens.end();
}

const_token_list_it_t find_expr_end(const token_list_t& tokens, const_token_list_it_t begin) {
    for (auto it = begin; it != tokens.end(); ++it) {
        TokenType type = it->get()->type();
        if (type == TokenType::TRIM_EXPR_CLOSE || type == TokenType::EXPR_CLOSE) {
            return it;
        }
    }
    return tokens.end();
}

const_token_list_it_t find_control_block_end(const token_list_t& tokens, const_token_list_it_t begin) {
    for (auto it = begin; it != tokens.end(); ++it) {
        TokenType type = it->get()->type();
        if (type == TokenType::TRIM_BLOCK_CLOSE || type == TokenType::BLOCK_CLOSE) {
            return it;
        }
    }
    return tokens.end();
}

const_token_list_it_t find_statement_end(const token_list_t& tokens, const_token_list_it_t begin) {
    for (auto it = begin; it != tokens.end(); ++it) {
        TokenType type = it->get()->type();
        switch (type) {
            case TokenType::TRIM_BLOCK_CLOSE:
            case TokenType::BLOCK_CLOSE:
            case TokenType::NEWLINE:
            case TokenType::COMMENT_LINE:
                return it;
            default:
                continue;
        }
    }
    return tokens.end();
}

const_token_list_it_t find_control_header_end(const token_list_t& tokens, const_token_list_it_t begin) {
    for (auto it = begin; it != tokens.end(); ++it) {
        TokenType type = it->get()->type();
        if (type == TokenType::BRACE_OPEN || type == TokenType::TRIM_BLOCK_CLOSE || type == TokenType::BLOCK_CLOSE) {
            return it;
        }
    }
    return tokens.end();
}

const_token_list_it_t find_closest_matching_close_parenthesis(const token_list_t& tokens, const_token_list_it_t begin) {
    ts_t count = 0;
    for (auto it = begin; it != tokens.end(); ++it) {
        TokenType type = it->get()->type();
        if (type == TokenType::PARENTH_OPEN) { ++count; }
        else if (type == TokenType::PARENTH_CLOSE) {
            if (count > 0) { --count; }
            else { return it; }
        }
    }
    return tokens.end();
}

const_token_list_it_t find_closest_matching_close_bracket(const token_list_t& tokens, const_token_list_it_t begin) {
    ts_t count = 0;
    for (auto it = begin; it != tokens.end(); ++it) {
        TokenType type = it->get()->type();
        if (type == TokenType::BRACKET_OPEN) { ++count; }
        else if (type == TokenType::BRACKET_CLOSE) {
            if (count > 0) { --count; }
            else { return it; }
        }
    }
    return tokens.end();
}
