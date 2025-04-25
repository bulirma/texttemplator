#include "texttemplator/ast/parser/Parser.h"

#include <memory>
#include <utility>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/ContainerNode.h"
#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/ForNode.h"
#include "texttemplator/ast/node/IfNode.h"
#include "texttemplator/ast/node/TextNode.h"
#include "texttemplator/ast/parser/ParseUtil.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"


Parser::Parser(const token_list_t& tokens, AssocArrVariable& memory, logger_ptr_t logger):
    m_tokens(tokens), m_memory(memory), m_expression_parser(m_tokens, m_memory, logger), m_logger(logger) {}

const_token_list_it_t Parser::parse_container(node_list_t& container, const_token_list_it_t begin,
                                              bool trim_left_next_text_node) {
    for (auto it = begin; it != m_tokens.end(); ++it) {
        switch (it->get()->type()) {
            case TokenType::TEXT: {
                const TextContentToken* token = static_cast<const TextContentToken*>(it->get());
                std::unique_ptr<TextNode> text_node =
                    std::make_unique<TextNode>(m_logger, Position::from_token(*token), token->text());
                if (trim_left_next_text_node) {
                    text_node->trim_left();
                    trim_left_next_text_node = false;
                }
                container.push_back(std::move(text_node));
                break;
            }
            case TokenType::TRIM_TMPL_COMMENT_OPEN: {
                TextNode* prev_text_node = dynamic_cast<TextNode*>(container[container.size()].get());
                prev_text_node->trim_right();
                break;
            }
            case TokenType::TRIM_TMPL_COMMENT_CLOSE:
                trim_left_next_text_node = true;
                break;
            case TokenType::TRIM_EXPR_OPEN: {
                TextNode* prev_text_node = dynamic_cast<TextNode*>(container[container.size()].get());
                prev_text_node->trim_right();
                [[fallthrough]];
            }
            case TokenType::EXPR_OPEN: {
                const_token_list_it_t end = find_expr_end(m_tokens, it + 1);
                if (end == m_tokens.end()) {
                    // TODO: handle unmatched expression block open directive (error)
                }
                if (end->get()->type() == TokenType::TRIM_EXPR_CLOSE) {
                    trim_left_next_text_node = true;
                }
                std::unique_ptr<ExprNode> expr_node = m_expression_parser.parse(it + 1, end);
                container.push_back(std::move(expr_node));
                break;
            }
            case TokenType::TRIM_BLOCK_OPEN: {
                TextNode* prev_text_node = dynamic_cast<TextNode*>(container[container.size()].get());
                prev_text_node->trim_right();
                [[fallthrough]];
            }
            case TokenType::BLOCK_OPEN: {
                TokenType next_token_type = (it + 1)->get()->type();
                if (next_token_type == TokenType::END || next_token_type == TokenType::ELSE) {
                    return it + 1;
                }
                it = parse_statements(container, it + 1, false);
                if (it->get()->type() == TokenType::TRIM_BLOCK_CLOSE) {
                    trim_left_next_text_node = true;
                }
                break;
            }
            default:
                // TODO: error
                break;
        }
    }
    return m_tokens.end();
}

const_token_list_it_t Parser::parse_statements(node_list_t& container, const_token_list_it_t begin, bool is_control) {
    const_token_list_it_t end = find_control_block_end(m_tokens, begin);
    for (auto it = begin; it != end;) {
        if (is_control && it->get()->type() == TokenType::BRACE_CLOSE) {
            return it;
        }
        if (it->get()->type() == TokenType::FOR) {
            it = parse_for(container, it + 1, is_control);
            if (it == end) { break; }
            continue;
        }
        // TODO: if statement

        const_token_list_it_t expr_end = find_statement_end(m_tokens, it);
        std::unique_ptr<ExprNode> expr_node = m_expression_parser.parse(it, expr_end);
        container.push_back(std::move(expr_node));
        if (expr_end == end) { break; }

        ++it;
    }
    if (is_control) {
        // TODO: handle unmatched open brace (error)
    }
    return end;
}

// TODO: foreach variant
const_token_list_it_t Parser::parse_for(node_list_t& container, const_token_list_it_t begin, bool is_control) {
    if (begin->get()->type() != TokenType::PARENTH_OPEN) {
        // TODO: handle the missing header opening parenthesis (error)
    }
    const_token_list_it_t init_end = find_closest_token(m_tokens, begin + 1, TokenType::COMMA_DELIM);
    const_token_list_it_t condition_end = find_closest_token(m_tokens, init_end + 1, TokenType::COMMA_DELIM);
    const_token_list_it_t header_end = find_control_header_end(m_tokens, condition_end + 1);
    const_token_list_it_t step_end = find_closest_token_backwards(m_tokens, header_end - 1, TokenType::PARENTH_CLOSE);
    std::unique_ptr<ExprNode> init_node = m_expression_parser.parse(begin + 1, init_end);
    std::unique_ptr<ExprNode> condition_node = m_expression_parser.parse(init_end + 1, condition_end);
    std::unique_ptr<ExprNode> step_node = m_expression_parser.parse(condition_end + 1, step_end);
    std::unique_ptr<ForNode> for_node = std::make_unique<ForNode>(m_logger,
                                                                  Position::from_token(*((begin - 1)->get())),
                                                                  std::move(init_node),
                                                                  std::move(condition_node), 
                                                                  std::move(step_node));
    TokenType header_end_type = header_end->get()->type();
    if (is_control && header_end_type != TokenType::BRACE_OPEN) {
        // TODO: handle early closing of block (error)
    }
    const_token_list_it_t end;
    if (header_end_type == TokenType::BRACE_OPEN) {
        end = parse_statements(for_node->m_body, header_end + 1, true);
    } else {
        end = parse_container(for_node->m_body, header_end + 1, header_end_type == TokenType::TRIM_BLOCK_CLOSE);
    }
    container.push_back(std::move(for_node));
    return end;
}

const_token_list_it_t Parser::parse_if(node_list_t& container, const_token_list_it_t begin, bool is_control) {
    if (begin->get()->type() != TokenType::PARENTH_OPEN) {
        // TODO: handle the missing header opening parenthesis (error)
    }
    const_token_list_it_t header_end = find_control_header_end(m_tokens, begin + 1);
    const_token_list_it_t condition_end =
        find_closest_token_backwards(m_tokens, header_end - 1, TokenType::PARENTH_CLOSE);
    std::unique_ptr<ExprNode> condition_node = m_expression_parser.parse(begin + 1, condition_end);
    std::unique_ptr<IfNode> if_node =
        std::make_unique<IfNode>(m_logger, Position::from_token(*((begin - 1)->get())), std::move(condition_node));
    TokenType header_end_type = header_end->get()->type();
    if (is_control && header_end_type != TokenType::BRACE_OPEN) {
        // TODO: handle early closing of block (error)
    }
    const_token_list_it_t end;
    if (header_end_type == TokenType::BRACE_OPEN) {
        end = parse_statements(if_node->m_body, header_end + 1, true);
    } else {
        bool trim_left_next_text_node = header_end_type == TokenType::TRIM_BLOCK_CLOSE;
        end = parse_container(if_node->m_body, header_end + 1, trim_left_next_text_node);
    }
    while (end->get()->type() == TokenType::ELSE) {
        TokenType next_token_type = (end + 1)->get()->type();
        if (next_token_type == TokenType::IF) {
            end = parse_if(container, end + 2, is_control);
            ContainerNode* else_node_observer =
                dynamic_cast<ContainerNode*>(container[container.size() - 1].release());
            container.pop_back();
            std::unique_ptr<ContainerNode> else_node = std::unique_ptr<ContainerNode>(else_node_observer);
            if_node->m_else = std::move(else_node);
        } else if (next_token_type == TokenType::BRACE_OPEN) {
            std::unique_ptr<ContainerNode> else_node =
                std::make_unique<ContainerNode>(m_logger, Position::from_token(*((end + 1)->get())));
            end = parse_statements(else_node->m_body, end + 2, true);
        } else if (next_token_type != TokenType::TRIM_BLOCK_CLOSE && next_token_type != TokenType::BLOCK_CLOSE) {
            // TODO: handle syntax error
        } else {
            bool trim_left_next_text_node = next_token_type == TokenType::TRIM_BLOCK_CLOSE;
            end = parse_container(if_node->m_body, header_end + 1, trim_left_next_text_node);
        }
        if (end == m_tokens.end()) {
            // TODO: handle syntax error
        }
    }
    return end;
}

void Parser::parse() {
    Position begin;
    ContainerNode root(m_logger, begin);
    const_token_list_it_t end = parse_container(root.m_body, m_tokens.begin());
    if (end != m_tokens.end()) {
        // TODO: handle unmatch end or else (syntax error)
    }
}
