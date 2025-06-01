#include "texttemplator/ast/parser/ControlDirectiveParser.h"

#include <memory>
#include <utility>

#include "texttemplator/Alias.h"
#include "texttemplator/Position.h"
#include "texttemplator/ast/node/ContainerNode.h"
#include "texttemplator/ast/node/NodeType.h"
#include "texttemplator/ast/parser/ParseResult.h"
#include "texttemplator/ast/parser/ParseUtil.h"
#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/ForNode.h"
#include "texttemplator/ast/node/BreakNode.h"
#include "texttemplator/ast/node/ContinueNode.h"
#include "texttemplator/ast/node/IfNode.h"
#include "texttemplator/exception/MemoryException.h"
#include "texttemplator/exception/ParseException.h"
#include "texttemplator/lexer/TokenType.h"


ControlDirectiveParser::ControlDirectiveParser(const token_list_t& tokens,
                                               std::shared_ptr<ExpressionParser> expression_parser,
                                               logger_ptr_t logger):
    m_tokens(tokens), m_expression_parser(expression_parser), m_logger(logger) {}

const_token_list_it_t ControlDirectiveParser::parse_if_header(node_list_t& container_body,
                                                              const_token_list_it_t begin,
                                                              bool inner) {
    if (begin->get()->type() != TokenType::PARENTH_OPEN) {
        ParseException::parsing_error_missing_control_header_opening_parenthesis(
            Position::from_token(*(begin->get())));
    }
    const_token_list_it_t header_end = find_control_header_end(m_tokens, begin + 1);
    const_token_list_it_t condition_end =
        find_closest_token_backwards(m_tokens, header_end - 1, TokenType::PARENTH_CLOSE);

    if (inner && header_end->get()->type() != TokenType::BRACE_OPEN) {
        ParseException::parsing_error_early_control_block_closing(Position::from_token(*(header_end->get())));
    }

    std::unique_ptr<ExprNode> condition_node = m_expression_parser->parse(begin + 1, condition_end);
    if (condition_node == nullptr) {
        throw ParseException::parsing_error_required_condition_expression(Position::from_token(*(begin->get())));
    }
    condition_node->silence();
    std::unique_ptr<IfNode> if_node;
    try {
        if_node = std::make_unique<IfNode>(m_logger, Position::from_token(*((begin - 1)->get())),
                                           std::move(condition_node));
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(Position::from_token(*(begin->get())), e.what());
    }
    container_body.push_back(std::move(if_node));
    return header_end;
}

const_token_list_it_t ControlDirectiveParser::parse_for_header(node_list_t& container_body,
                                                               const_token_list_it_t begin,
                                                               bool inner) {
    if (begin->get()->type() != TokenType::PARENTH_OPEN) {
        ParseException::parsing_error_missing_control_header_opening_parenthesis(
            Position::from_token(*(begin->get())));
    }
    const_token_list_it_t init_end = find_closest_token(m_tokens, begin + 1, TokenType::COMMA_DELIM);
    const_token_list_it_t condition_end = find_closest_token(m_tokens, init_end + 1, TokenType::COMMA_DELIM);
    const_token_list_it_t header_end = find_control_header_end(m_tokens, condition_end + 1);
    const_token_list_it_t step_end = find_closest_token_backwards(m_tokens, header_end - 1, TokenType::PARENTH_CLOSE);

    if (inner && header_end->get()->type() != TokenType::BRACE_OPEN) {
        ParseException::parsing_error_early_control_block_closing(Position::from_token(*(header_end->get())));
    }

    if (m_logger != nullptr) {
        m_logger->trace("parsing init expression");
    }
    std::unique_ptr<ExprNode> init_node = m_expression_parser->parse(begin + 1, init_end);
    init_node->silence();
    if (m_logger != nullptr) {
        m_logger->trace("parsing condition expression");
    }
    std::unique_ptr<ExprNode> condition_node = m_expression_parser->parse(init_end + 1, condition_end);
    if (condition_node == nullptr) {
        throw ParseException::parsing_error_required_condition_expression(Position::from_token(*(begin->get())));
    }
    condition_node->silence();
    if (m_logger != nullptr) {
        m_logger->trace("parsing step expression");
    }
    std::unique_ptr<ExprNode> step_node = m_expression_parser->parse(condition_end + 1, step_end);
    step_node->silence();
    std::unique_ptr<ForNode> for_node;
    try {
         for_node = std::make_unique<ForNode>(m_logger,
                                              Position::from_token(*((begin - 1)->get())),
                                              std::move(init_node),
                                              std::move(condition_node), 
                                              std::move(step_node));
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(Position::from_token(*(begin->get())), e.what());
    }
    container_body.push_back(std::move(for_node));
    return header_end;
}

const_token_list_it_t ControlDirectiveParser::parse_statements(node_list_t& container_body,
                                                               const_token_list_it_t begin) {
    auto it = begin;
    IfNode* last_if_subnode = nullptr;
    while (it != m_tokens.end()) {
        it = ignore_newlines(m_tokens, it);
        TokenType type = it->get()->type();
        switch (type) {
            case TokenType::BRACE_CLOSE:
                return it + 1;
            case TokenType::IF: {
                if (m_logger != nullptr) {
                    m_logger->debug("parsing if at {0}:{1}",
                                    it->get()->line(), it->get()->start_column());
                }
                it = parse_if_header(container_body, it + 1, true);
                IfNode* if_node = dynamic_cast<IfNode*>(container_body[container_body.size() - 1].get());
                it = parse_statements(if_node->m_body, it + 1);
                last_if_subnode = if_node;
                break;
            }
            case TokenType::ELSE: {
                IfNode* if_node = last_if_subnode;
                if (if_node == nullptr) {
                    Node* node = dynamic_cast<Node*>(container_body[container_body.size() - 1].get());
                    if (node->type() != NodeType::IF) {
                        throw ParseException::parsing_error_missing_if_statement(Position::from_token(*(it->get())));
                    }
                    if_node = dynamic_cast<IfNode*>(node);
                }
                if ((it + 1)->get()->type() == TokenType::IF) {
                    if (m_logger != nullptr) {
                        m_logger->debug("parsing else if at {0}:{1}",
                                        it->get()->line(), it->get()->start_column());
                    }
                    node_list_t node_list;
                    it = parse_if_header(node_list, it + 2, true);
                    if_node->m_else = std::unique_ptr<ContainerNode>(
                        dynamic_cast<ContainerNode*>(node_list[0].release()));
                    last_if_subnode = dynamic_cast<IfNode*>(if_node->m_else.get());
                } else {
                    if (m_logger != nullptr) {
                        m_logger->debug("parsing else at {0}:{1}",
                                        it->get()->line(), it->get()->start_column());
                    }
                    try {
                        std::unique_ptr<ContainerNode> container =
                            std::make_unique<ContainerNode>(m_logger, Position::from_token(*(it->get())));
                        if_node->m_else = std::move(container);
                    } catch (const std::bad_alloc& e) {
                        throw MemoryException::allocation_error_not_enough_memory(
                            Position::from_token(*(begin->get())), e.what());
                    }
                    ++it;
                }
                ContainerNode* else_node = dynamic_cast<ContainerNode*>(if_node->m_else.get());
                it = parse_statements(else_node->m_body, it + 1);
                break;
            }
            case TokenType::FOR: {
                if (m_logger != nullptr) {
                    m_logger->debug("parsing for at {0}:{1}",
                                    it->get()->line(), it->get()->start_column());
                }
                it = parse_for_header(container_body, it + 1, true);
                ForNode* for_node = dynamic_cast<ForNode*>(container_body[container_body.size() - 1].get());
                it = parse_statements(for_node->m_body, it + 1);
                break;
            }
            case TokenType::BREAK: {
                if (m_logger != nullptr) {
                    m_logger->debug("encountered break at {0}:{1}",
                                    it->get()->line(), it->get()->start_column());
                }
                Position allocation_position = Position::from_token(*(it->get()));
                try {
                    std::unique_ptr<BreakNode>&& var_node =
                        std::make_unique<BreakNode>(m_logger, allocation_position);
                    container_body.push_back(std::move(var_node));
                } catch (const std::bad_alloc& e) {
                    throw MemoryException::allocation_error_not_enough_memory(allocation_position, e.what());
                }
                ++it;
                break;
            }
            case TokenType::CONTINUE: {
                if (m_logger != nullptr) {
                    m_logger->debug("encountered continue at {0}:{1}",
                                    it->get()->line(), it->get()->start_column());
                }
                Position allocation_position = Position::from_token(*(it->get()));
                try {
                    std::unique_ptr<ContinueNode>&& var_node =
                        std::make_unique<ContinueNode>(m_logger, allocation_position);
                    container_body.push_back(std::move(var_node));
                } catch (const std::bad_alloc& e) {
                    throw MemoryException::allocation_error_not_enough_memory(allocation_position, e.what());
                }
                ++it;
                break;
            }
            case TokenType::IDENTIFIER:
            case TokenType::INT_LIT:
            case TokenType::FLOAT_LIT:
            case TokenType::BOOL_LIT:
            case TokenType::STRING_LIT:
            case TokenType::FLOAT_INF:
            case TokenType::FLOAT_NAN: {
                if (m_logger != nullptr) {
                    m_logger->debug("parsing expression at {0}:{1}",
                                    it->get()->line(), it->get()->start_column());
                }
                const_token_list_it_t end = find_statement_end(m_tokens, it + 1);
                std::unique_ptr<ExprNode> expr_node = m_expression_parser->parse(it, end);
                expr_node->silence();
                container_body.push_back(std::move(expr_node));
                it = end;
                break;
            }
            default:
                throw ParseException::parsing_error_syntax_error(Position::from_token(*(it->get())));
                break;
        }
    }
    throw ParseException::parsing_error_unexpected_end();
}

ControlDirectiveParserResult ControlDirectiveParser::parse(node_list_t& container_body,
                                                           const_token_list_it_t begin,
                                                           IfNode* last_if_subnode) {
    const_token_list_it_t end = find_control_block_end(m_tokens, begin);
    ContainerNode* last_subnode = nullptr;
    auto it = begin;
    while (it != end) {
        if (it == m_tokens.end()) {
            throw ParseException::parsing_error_unexpected_end();
        }
        it = ignore_newlines(m_tokens, it);
        TokenType type = it->get()->type();
        switch (type) {
            case TokenType::END: {
                if (m_logger != nullptr) {
                    m_logger->debug("encountered container end at {0}:{1}",
                                    it->get()->line(), it->get()->start_column());
                }
                it = ignore_newlines(m_tokens, it + 1);
                TokenType next_type = it->get()->type();
                bool block_end = false;
                bool trim = false;
                if (next_type == TokenType::BLOCK_CLOSE) {
                    block_end = true;
                } else if (next_type == TokenType::TRIM_BLOCK_CLOSE) {
                    block_end = true;
                    trim = true;
                }
                return ControlDirectiveParserResult(block_end ? it + 1 : it,
                                                    YieldResultMeansType::END, block_end, trim, last_subnode);
            }
            case TokenType::TRIM_BLOCK_CLOSE:
            case TokenType::BLOCK_CLOSE:
                continue;
            case TokenType::IF: {
                if (m_logger != nullptr) {
                    m_logger->debug("parsing if at {0}:{1}",
                                    it->get()->line(), it->get()->start_column());
                }
                it = parse_if_header(container_body, it + 1, true);
                TokenType open_type = it->get()->type();
                IfNode* if_node = dynamic_cast<IfNode*>(container_body[container_body.size() - 1].get());
                if (open_type == TokenType::BRACE_OPEN) {
                    it = parse_statements(if_node->m_body, it + 1);
                } else if (open_type != TokenType::TRIM_BLOCK_CLOSE && open_type != TokenType::BLOCK_CLOSE) {
                    throw ParseException::parsing_error_syntax_error(Position::from_token(*(it->get())));
                } else {
                    last_subnode = if_node;
                }
                last_if_subnode = if_node;
                break;
            }
            case TokenType::ELSE: {
                IfNode* if_node = last_if_subnode;
                if (if_node == nullptr) {
                    return ControlDirectiveParserResult(it, YieldResultMeansType::ELSE, false, false, nullptr);
                }
                if ((it + 1)->get()->type() == TokenType::IF) {
                    if (m_logger != nullptr) {
                        m_logger->debug("parsing else if at {0}:{1}",
                                        it->get()->line(), it->get()->start_column());
                    }
                    node_list_t node_list;
                    it = parse_if_header(node_list, it + 2, true);
                    if_node->m_else = std::unique_ptr<ContainerNode>(
                        dynamic_cast<ContainerNode*>(node_list[0].release()));
                    last_if_subnode = dynamic_cast<IfNode*>(if_node->m_else.get());
                } else {
                    if (m_logger != nullptr) {
                        m_logger->debug("parsing else at {0}:{1}",
                                        it->get()->line(), it->get()->start_column());
                    }
                    try {
                        std::unique_ptr<ContainerNode> container =
                            std::make_unique<ContainerNode>(m_logger, Position::from_token(*(it->get())));
                        if_node->m_else = std::move(container);
                    } catch (const std::bad_alloc& e) {
                        throw MemoryException::allocation_error_not_enough_memory(
                            Position::from_token(*(begin->get())), e.what());
                    }
                    it = ignore_newlines(m_tokens, it + 1);
                }
                TokenType open_type = it->get()->type();
                if (open_type == TokenType::BRACE_OPEN) {
                    ContainerNode* else_node = dynamic_cast<ContainerNode*>(if_node->m_else.get());
                    it = parse_statements(else_node->m_body, it + 1);
                } else if (open_type != TokenType::TRIM_BLOCK_CLOSE && open_type != TokenType::BLOCK_CLOSE) {
                    throw ParseException::parsing_error_syntax_error(Position::from_token(*(it->get())));
                } else {
                    last_subnode = if_node->m_else.get();
                }
                break;
            }
            case TokenType::FOR: {
                if (m_logger != nullptr) {
                    m_logger->debug("parsing for at {0}:{1}",
                                    it->get()->line(), it->get()->start_column());
                }
                it = parse_for_header(container_body, it + 1, true);
                TokenType open_type = it->get()->type();
                ForNode* for_node = dynamic_cast<ForNode*>(container_body[container_body.size() - 1].get());
                if (open_type == TokenType::BRACE_OPEN) {
                    it = parse_statements(for_node->m_body, it + 1);
                } else if (open_type != TokenType::TRIM_BLOCK_CLOSE && open_type != TokenType::BLOCK_CLOSE) {
                    throw ParseException::parsing_error_syntax_error(Position::from_token(*(it->get())));
                } else {
                    last_subnode = for_node;
                }
                break;
            }
            case TokenType::BREAK: {
                if (m_logger != nullptr) {
                    m_logger->debug("encountered break at {0}:{1}",
                                    it->get()->line(), it->get()->start_column());
                }
                Position allocation_position = Position::from_token(*(it->get()));
                try {
                    std::unique_ptr<BreakNode>&& var_node =
                        std::make_unique<BreakNode>(m_logger, allocation_position);
                    container_body.push_back(std::move(var_node));
                } catch (const std::bad_alloc& e) {
                    throw MemoryException::allocation_error_not_enough_memory(allocation_position, e.what());
                }
                ++it;
                break;
            }
            case TokenType::CONTINUE: {
                if (m_logger != nullptr) {
                    m_logger->debug("encountered continue at {0}:{1}",
                                    it->get()->line(), it->get()->start_column());
                }
                Position allocation_position = Position::from_token(*(it->get()));
                try {
                    std::unique_ptr<ContinueNode>&& var_node =
                        std::make_unique<ContinueNode>(m_logger, allocation_position);
                    container_body.push_back(std::move(var_node));
                } catch (const std::bad_alloc& e) {
                    throw MemoryException::allocation_error_not_enough_memory(allocation_position, e.what());
                }
                ++it;
                break;
            }
            case TokenType::IDENTIFIER:
            case TokenType::INT_LIT:
            case TokenType::FLOAT_LIT:
            case TokenType::BOOL_LIT:
            case TokenType::STRING_LIT:
            case TokenType::FLOAT_INF:
            case TokenType::FLOAT_NAN: {
                if (m_logger != nullptr) {
                    m_logger->debug("parsing expression at {0}:{1}",
                                    it->get()->line(), it->get()->start_column());
                }
                const_token_list_it_t expr_end = find_statement_end(m_tokens, it + 1);
                std::unique_ptr<ExprNode> expr_node = m_expression_parser->parse(it, expr_end);
                expr_node->silence();
                container_body.push_back(std::move(expr_node));
                it = expr_end;
                break;
            }
            default:
                throw ParseException::parsing_error_syntax_error(Position::from_token(*(it->get())));
                break;
        }
    }
    bool trim = it->get()->type() == TokenType::TRIM_BLOCK_CLOSE;
    return ControlDirectiveParserResult(it + 1, YieldResultMeansType::NORMAL, false, trim, last_subnode);
}
