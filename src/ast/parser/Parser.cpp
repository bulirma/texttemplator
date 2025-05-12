#include "texttemplator/ast/parser/Parser.h"

#include <memory>
#include <utility>

#include "texttemplator/Alias.h"
#include "texttemplator/Position.h"
#include "texttemplator/ast/node/AssignmentNode.h"
#include "texttemplator/ast/node/ContainerNode.h"
#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/ForNode.h"
#include "texttemplator/ast/node/IfNode.h"
#include "texttemplator/ast/node/TextNode.h"
#include "texttemplator/ast/parser/ParseUtil.h"
#include "texttemplator/exception/ParseException.h"
#include "texttemplator/exception/MemoryException.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/lexer/TokenType.h"


Parser::Parser(const token_list_t& tokens, std::shared_ptr<Memory> memory, logger_ptr_t logger):
    m_tokens(tokens), m_memory(memory), m_expression_parser(m_tokens, m_memory, logger), m_logger(logger) {}

const_token_list_it_t Parser::parse_container(node_list_t& container, const_token_list_it_t begin,
                                              bool trim_left_next_text_node) {

    const_token_list_it_t it = begin;
    try {
        for (; it != m_tokens.end(); ++it) {
            m_logger->info(TokenTypeRepr[static_cast<ts_t>(it->get()->type())]);
            switch (it->get()->type()) {
                case TokenType::TEXT: {
                    if (m_logger != nullptr) {
                        m_logger->debug("encountered text at {0}:{1}",
                                        it->get()->line(), it->get()->start_column());
                    }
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
                    TextNode* prev_text_node = dynamic_cast<TextNode*>(container[container.size() - 1].get());
                    prev_text_node->trim_right();
                    break;
                }
                case TokenType::TRIM_TMPL_COMMENT_CLOSE:
                    trim_left_next_text_node = true;
                    break;
                case TokenType::TRIM_EXPR_OPEN: {
                    TextNode* prev_text_node = dynamic_cast<TextNode*>(container[container.size() - 1].get());
                    prev_text_node->trim_right();
                    [[fallthrough]];
                }
                case TokenType::EXPR_OPEN: {
                    if (m_logger != nullptr) {
                        m_logger->debug("encountered expression block at {0}:{1}",
                                        it->get()->line(), it->get()->start_column());
                    }
                    const_token_list_it_t end = find_expr_end(m_tokens, it + 1);
                    if (end == m_tokens.end()) {
                        if (m_logger != nullptr) {
                            m_logger->error("syntax error - unexpected template end (unmatched expression opening)");
                        }
                        throw ParseException::parsing_error_unexpected_end();
                    }
                    if (end->get()->type() == TokenType::TRIM_EXPR_CLOSE) {
                        trim_left_next_text_node = true;
                    }
                    std::unique_ptr<ExprNode> expr_node = m_expression_parser.parse(it + 1, end);
                    container.push_back(std::move(expr_node));
                    it = end;
                    break;
                }
                case TokenType::TRIM_BLOCK_OPEN: {
                    TextNode* prev_text_node = dynamic_cast<TextNode*>(container[container.size() - 1].get());
                    prev_text_node->trim_right();
                    [[fallthrough]];
                }
                case TokenType::BLOCK_OPEN: {
                    if (m_logger != nullptr) {
                        m_logger->debug("encountered control block at {0}:{1}",
                                        it->get()->line(), it->get()->start_column());
                    }
                    TokenType next_token_type = (it + 1)->get()->type();
                    if (next_token_type == TokenType::END || next_token_type == TokenType::ELSE) {
                        return it + 1;
                    }
                    it = parse_statements(container, it + 1, false);
                    m_logger->info(TokenTypeRepr[static_cast<ts_t>(it->get()->type())]);
                    if (it->get()->type() == TokenType::END) {
                        return it + 1;
                    }
                    if (it->get()->type() == TokenType::TRIM_BLOCK_CLOSE) {
                        trim_left_next_text_node = true;
                    }
                    break;
                }
                default:
                    if (m_logger != nullptr) {
                        m_logger->error("syntax error - unexpected token: {0}",
                                        TokenTypeRepr[static_cast<ts_t>(it->get()->type())]);
                    }
                    throw ParseException::parsing_error_syntax_error(Position::from_token(*(it->get())));
            }
        }
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(Position::from_token(*(it->get())), e.what());
    }
    return m_tokens.end();
}

const_token_list_it_t Parser::parse_statements(node_list_t& container, const_token_list_it_t begin, bool is_control) {
    const_token_list_it_t end = find_control_block_end(m_tokens, begin);
    for (auto it = begin; it != end;) {
        it = ignore_newlines(m_tokens, it);
        TokenType type = it->get()->type();
        m_logger->info(TokenTypeRepr[static_cast<ts_t>(type)]);
        if (is_control && type == TokenType::BRACE_CLOSE) {
            return it;
        }
        if (!is_control && type == TokenType::END) {
            return it + 1;
        }
        if (type == TokenType::FOR) {
            if (m_logger != nullptr) {
                m_logger->debug("encountered for loop at {0}:{1}",
                                it->get()->line(), it->get()->start_column());
            }
            it = parse_for(container, it + 1, is_control);
            if (it->get()->type() == TokenType::BRACE_CLOSE) {
                ++it;
                continue;
            }
            if (it == end) { break; }
            if (it->get()->type() == TokenType::END) {
                return it;
            }
            continue;
        }
        if (type == TokenType::IF) {
            if (m_logger != nullptr) {
                m_logger->debug("encountered if statement at {0}:{1}",
                                it->get()->line(), it->get()->start_column());
            }
            it = parse_if(container, it + 1, is_control);
            if (it->get()->type() == TokenType::BRACE_CLOSE) {
                ++it;
                continue;
            }
            if (it == end) { break; }
            if (it->get()->type() == TokenType::END) {
                return it;
            }
            continue;
        }

        if (m_logger != nullptr) {
            m_logger->debug("parsing statement expression at {0}:{1}",
                            it->get()->line(), it->get()->start_column());
        }
        const_token_list_it_t expr_end = find_statement_end(m_tokens, it);
        std::unique_ptr<ExprNode> expr_node = m_expression_parser.parse(it, expr_end);
        container.push_back(std::move(expr_node));
        if (expr_end == end) { break; }
        it = expr_end;
    }
    if (is_control) {
        throw ParseException::parsing_error_unmatched_opening_brace(Position::from_token(*(end->get())));
    }
    return end;
}

// TODO: foreach variant
const_token_list_it_t Parser::parse_for(node_list_t& container, const_token_list_it_t begin, bool is_control) {
    if (begin->get()->type() != TokenType::PARENTH_OPEN) {
        ParseException::parsing_error_missing_control_header_opening_parenthesis(
            Position::from_token(*(begin->get())));
    }
    const_token_list_it_t init_end = find_closest_token(m_tokens, begin + 1, TokenType::COMMA_DELIM);
    const_token_list_it_t condition_end = find_closest_token(m_tokens, init_end + 1, TokenType::COMMA_DELIM);
    const_token_list_it_t header_end = find_control_header_end(m_tokens, condition_end + 1);
    const_token_list_it_t step_end = find_closest_token_backwards(m_tokens, header_end - 1, TokenType::PARENTH_CLOSE);
    if (m_logger != nullptr) {
        m_logger->trace("parsing init expression");
    }
    std::unique_ptr<ExprNode> init_node = m_expression_parser.parse(begin + 1, init_end);
    if (m_logger != nullptr) {
        m_logger->trace("parsing condition expression");
    }
    std::unique_ptr<ExprNode> condition_node = m_expression_parser.parse(init_end + 1, condition_end);
    if (m_logger != nullptr) {
        m_logger->trace("parsing step expression");
    }
    std::unique_ptr<ExprNode> step_node = m_expression_parser.parse(condition_end + 1, step_end);
    std::unique_ptr<ForNode> for_node;
    //if (step_node->type() == NodeType::ASSIGN) {
    //    dynamic_cast<AssignmentNode*>(step_node.get())->print_left_var_id();
    //}
    try {
         for_node = std::make_unique<ForNode>(m_logger,
                                              Position::from_token(*((begin - 1)->get())),
                                              std::move(init_node),
                                              std::move(condition_node), 
                                              std::move(step_node));
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(Position::from_token(*(begin->get())), e.what());
    }
    TokenType header_end_type = header_end->get()->type();
    if (is_control && header_end_type != TokenType::BRACE_OPEN) {
        ParseException::parsing_error_early_control_block_closing(Position::from_token(*(header_end->get())));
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
    m_logger->info("parsing if at {0}:{1}", begin->get()->line(), begin->get()->start_column());
    if (begin->get()->type() != TokenType::PARENTH_OPEN) {
        ParseException::parsing_error_missing_control_header_opening_parenthesis(
            Position::from_token(*(begin->get())));
    }
    const_token_list_it_t header_end = find_control_header_end(m_tokens, begin + 1);
    const_token_list_it_t condition_end =
        find_closest_token_backwards(m_tokens, header_end - 1, TokenType::PARENTH_CLOSE);
    std::unique_ptr<ExprNode> condition_node = m_expression_parser.parse(begin + 1, condition_end);
    std::unique_ptr<IfNode> if_node;
    try {
        if_node = std::make_unique<IfNode>(m_logger, Position::from_token(*((begin - 1)->get())),
                                           std::move(condition_node));
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(Position::from_token(*(begin->get())), e.what());
    }
    TokenType header_end_type = header_end->get()->type();
    if (is_control && header_end_type != TokenType::BRACE_OPEN) {
        ParseException::parsing_error_early_control_block_closing(Position::from_token(*(header_end->get())));
    }
    const_token_list_it_t end;
    if (header_end_type == TokenType::BRACE_OPEN) {
        end = parse_statements(if_node->m_body, header_end + 1, true);
    } else {
        bool trim_left_next_text_node = header_end_type == TokenType::TRIM_BLOCK_CLOSE;
        end = parse_container(if_node->m_body, header_end + 1, trim_left_next_text_node);
    }
    m_logger->info("continuation of if statement after if body at {0}:{1}", 
                   header_end->get()->line(), header_end->get()->start_column());
    while (end->get()->type() == TokenType::ELSE) {
        if (m_logger != nullptr) {
            m_logger->debug("encountered else branch at {0}:{1}",
                            end->get()->line(), end->get()->start_column());
        }
        TokenType next_token_type = (end + 1)->get()->type();
        if (next_token_type == TokenType::IF) {
            if (m_logger != nullptr) {
                m_logger->debug("encoutered (inner) if of else branch at {0}:{1}",
                                (end + 1)->get()->line(), (end + 1)->get()->start_column());
            }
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
            const Token& token = *((end + 1)->get());
            if (m_logger != nullptr) {
                m_logger->error("syntax error - ivalid token at {0}:{1}", token.line(), token.start_column());
            }
            throw ParseException::parsing_error_syntax_error(Position::from_token(token));
        } else {
            bool trim_left_next_text_node = next_token_type == TokenType::TRIM_BLOCK_CLOSE;
            end = parse_container(if_node->m_body, header_end + 1, trim_left_next_text_node);
        }
        if (end == m_tokens.end()) {
            if (m_logger != nullptr) {
                m_logger->error("syntax error - unexpected template end");
            }
            throw ParseException::parsing_error_unexpected_end();
        }
    }
    return end;
}

ContainerNode Parser::parse() {
    Position begin;
    ContainerNode root(m_logger, begin);
    const_token_list_it_t end = parse_container(root.m_body, m_tokens.begin());
    if (end != m_tokens.end()) {
        const Token& token = *(end->get());
        if (m_logger != nullptr) {
            m_logger->error("syntax error at {0}:{1} - probably unmatched end or else",
                            token.line(), token.start_column());
        }
        throw ParseException::parsing_error_syntax_error(Position::from_token(token));
    }
    return root;
}
