#include "texttemplator/ast/parser/ControlDirectiveParser.h"

#include <memory>
#include <utility>

#include "texttemplator/Alias.h"
#include "texttemplator/Position.h"
#include "texttemplator/ast/node/ContainerNode.h"
#include "texttemplator/ast/node/NodeType.h"
#include "texttemplator/ast/parser/ParseUtil.h"
#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/ForNode.h"
#include "texttemplator/ast/node/IfNode.h"
#include "texttemplator/exception/MemoryException.h"
#include "texttemplator/exception/ParseException.h"
#include "texttemplator/lexer/TokenType.h"


ControlDirectiveParserResult::ControlDirectiveParserResult():
    m_construct(), m_trim_next_text_node_left(false), m_last_subnode(nullptr) {}

ControlDirectiveParserResult::ControlDirectiveParserResult(ControlDirectiveConstruct construct,
                                                           bool trim_next_text_node_left,
                                                           ContainerNode* last_subnode):
    m_construct(construct), m_trim_next_text_node_left(trim_next_text_node_left),
    m_last_subnode(last_subnode) {}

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
    if (m_logger != nullptr) {
        m_logger->trace("parsing condition expression");
    }
    std::unique_ptr<ExprNode> condition_node = m_expression_parser->parse(init_end + 1, condition_end);
    if (m_logger != nullptr) {
        m_logger->trace("parsing step expression");
    }
    std::unique_ptr<ExprNode> step_node = m_expression_parser->parse(condition_end + 1, step_end);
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
    bool last_if = false;
    while (true) {
        it = ignore_newlines(m_tokens, it);
        TokenType type = it->get()->type();
        switch (type) {
            case TokenType::BRACE_CLOSE:
                return it + 1;
            case TokenType::IF:
                it = parse_if_header(container_body, it + 1, true);
                last_if = true;
                break;
            case TokenType::ELSE: {
                if (!last_if) {
                    // TODO: syntax error
                }
                IfNode* if_node = dynamic_cast<IfNode*>(container_body[container_body.size() - 1].get());
                if ((it + 1)->get()->type() == TokenType::IF) {
                    node_list_t node_list;
                    it = parse_if_header(node_list, it + 1, true);
                    if_node->m_else = std::unique_ptr<ContainerNode>(
                        dynamic_cast<ContainerNode*>(node_list[0].release()));
                } else {
                    last_if = false;
                    std::unique_ptr<ContainerNode> container =
                        std::make_unique<ContainerNode>(m_logger, Position::from_token(*(it->get())));
                    if_node->m_else = std::move(container);
                    ++it;
                }
                it = parse_statements(if_node->m_body, it + 1);
                break;
            }
            case TokenType::FOR: {
                last_if = false;
                it = parse_for_header(container_body, it + 1, true);
                ForNode* for_node = dynamic_cast<ForNode*>(container_body[container_body.size() - 1].get());
                it = parse_statements(for_node->m_body, it + 1);
                break;
            }
            case TokenType::IDENTIFIER:
            case TokenType::INT_LIT:
            case TokenType::FLOAT_LIT:
            case TokenType::BOOL_LIT:
            case TokenType::STRING_LIT:
            case TokenType::FLOAT_INF:
            case TokenType::FLOAT_NAN: {
                const_token_list_it_t end = find_expr_end(m_tokens, it + 1);
                std::unique_ptr<ExprNode> expr_node = m_expression_parser->parse(it + 1, end);
                container_body.push_back(std::move(expr_node));
                it = end;
                break;
            }
            default:
                // TODO: error
                break;
        }
    }
}

ControlDirectiveParserResult ControlDirectiveParser::parse(node_list_t& container_body,
                                                           const_token_list_it_t begin) {
    const_token_list_it_t end = find_control_block_end(m_tokens, begin);
    ControlDirectiveConstruct construct = ControlDirectiveConstruct::STATEMENTS;
    ContainerNode* last_subnode = nullptr;
    auto it = begin;
    while (it != end) {
        it = ignore_newlines(m_tokens, it);
        TokenType type = it->get()->type();
        switch (type) {
            case TokenType::TRIM_BLOCK_CLOSE:
            case TokenType::BLOCK_CLOSE:
                continue;
            case TokenType::IF: {
                it = parse_if_header(container_body, it + 1, true);
                TokenType open_type = it->get()->type();
                IfNode* if_node = dynamic_cast<IfNode*>(container_body[container_body.size() - 1].get());
                if (open_type == TokenType::BRACE_OPEN) {
                    it = parse_statements(if_node->m_body, it + 1);
                } else if (open_type != TokenType::TRIM_BLOCK_OPEN && open_type != TokenType::BLOCK_CLOSE) {
                    // TODO: error
                } else {
                    construct = ControlDirectiveConstruct::IF_HEADER;
                    last_subnode = if_node;
                }
                break;
            }
            case TokenType::ELSE: {
                Node* node = dynamic_cast<Node*>(container_body[container_body.size() - 1].get());
                if (node->type() != NodeType::IF) {
                    // TODO: syntax error
                }
                IfNode* if_node = dynamic_cast<IfNode*>(node);
                bool else_if = false;
                if ((it + 1)->get()->type() == TokenType::IF) {
                    else_if = true;
                    node_list_t node_list;
                    it = parse_if_header(node_list, it + 1, true);
                    if_node->m_else = std::unique_ptr<ContainerNode>(
                        dynamic_cast<ContainerNode*>(node_list[0].release()));
                } else {
                    std::unique_ptr<ContainerNode> container =
                        std::make_unique<ContainerNode>(m_logger, Position::from_token(*(it->get())));
                    if_node->m_else = std::move(container);
                    it = ignore_newlines(m_tokens, it + 1);
                }
                TokenType open_type = it->get()->type();
                if (open_type == TokenType::BRACE_OPEN) {
                    it = parse_statements(if_node->m_body, it + 1);
                } else if (open_type != TokenType::TRIM_BLOCK_OPEN && open_type != TokenType::BLOCK_CLOSE) {
                    // TODO: error
                } else {
                    if (else_if) {
                        construct = ControlDirectiveConstruct::ELSE_IF_HEADER;
                    } else {
                        construct = ControlDirectiveConstruct::ELSE_HEADER;
                    }
                    last_subnode = if_node->m_else.get();
                }
                break;
            }
            case TokenType::FOR: {
                it = parse_for_header(container_body, it + 1, true);
                TokenType open_type = it->get()->type();
                ForNode* for_node = dynamic_cast<ForNode*>(container_body[container_body.size() - 1].get());
                if (open_type == TokenType::BRACE_OPEN) {
                    it = parse_statements(for_node->m_body, it + 1);
                } else if (open_type != TokenType::TRIM_BLOCK_OPEN && open_type != TokenType::BLOCK_CLOSE) {
                    // TODO: error
                } else {
                    construct = ControlDirectiveConstruct::FOR_HEADER;
                    last_subnode = for_node;
                }
                break;
            }
            case TokenType::IDENTIFIER:
            case TokenType::INT_LIT:
            case TokenType::FLOAT_LIT:
            case TokenType::BOOL_LIT:
            case TokenType::STRING_LIT:
            case TokenType::FLOAT_INF:
            case TokenType::FLOAT_NAN: {
                const_token_list_it_t expr_end = find_expr_end(m_tokens, it + 1);
                std::unique_ptr<ExprNode> expr_node = m_expression_parser->parse(it + 1, expr_end);
                container_body.push_back(std::move(expr_node));
                it = expr_end;
                break;
            }
            default:
                // TODO: error
                break;
        }
    }
    bool trim = it->get()->type() == TokenType::TRIM_BLOCK_CLOSE;
    return ControlDirectiveParserResult(construct, trim, last_subnode);
}
