#include "texttemplator/ast/parser/Parser.h"

#include <memory>
#include <utility>

#include "texttemplator/Alias.h"
#include "texttemplator/Position.h"
#include "texttemplator/ast/node/ContainerNode.h"
#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/IfNode.h"
#include "texttemplator/ast/node/TextNode.h"
#include "texttemplator/ast/parser/ParseResult.h"
#include "texttemplator/ast/parser/ParseUtil.h"
#include "texttemplator/exception/ParseException.h"
#include "texttemplator/exception/MemoryException.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/lexer/TokenType.h"


Parser::Parser(const token_list_t& tokens, std::shared_ptr<Memory> memory, logger_ptr_t logger):
    m_tokens(tokens),
    m_memory(memory),
    m_expression_parser(std::make_shared<ExpressionParser>(m_tokens, m_memory, logger)),
    m_logger(logger),
    m_control_parser(m_tokens, m_expression_parser, m_logger) {}

ParseContainerResult Parser::parse_container(node_list_t& container, const_token_list_it_t begin,
                                             bool& trim_left_next_text_node) {

    const_token_list_it_t it = begin;
    try {
        for (; it != m_tokens.end(); ++it) {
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
                    std::unique_ptr<ExprNode> expr_node = m_expression_parser->parse(it + 1, end);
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
                    ++it;
                    bool loop = true;
                    bool provide_last_if_subnode = false;
                    ContainerNode* last_subnode = nullptr;

                    // this loop handels a logical block of control directives
                    while (loop) {
                        loop = false;
                        ControlDirectiveParserResult control_result(m_tokens.end());

                        if (provide_last_if_subnode) {
                            // this handles finding the matching nested IfNode
                            // to which the else a potential else branch can be attached
                            Node* node = dynamic_cast<Node*>(container[container.size() - 1].get());
                            if (node->type() != NodeType::IF) {
                                throw ParseException::parsing_error_missing_if_statement(
                                    Position::from_token(*(it->get())));
                            }
                            IfNode* if_node = dynamic_cast<IfNode*>(node);
                            while (if_node->m_else != nullptr) {
                                if (if_node->m_else->type() != NodeType::IF) {
                                    break;
                                }
                                if_node = dynamic_cast<IfNode*>(if_node->m_else.get());
                            }
                            control_result = m_control_parser.parse(
                                last_subnode == nullptr ? container : last_subnode->m_body, it, if_node);
                        } else {
                            control_result = m_control_parser.parse(
                                last_subnode == nullptr ? container : last_subnode->m_body, it);
                        }

                        it = control_result.m_it;
                        trim_left_next_text_node = control_result.m_trim_next_text_node_left;

                        // end of control directive block (either due to `end` or `else`)
                        if (control_result.m_means != YieldResultMeansType::NORMAL) {
                            auto result = ParseContainerResult(it);
                            result.m_means = control_result.m_means;
                            result.m_block_continue = !control_result.m_is_block_end;
                            result.m_last_subnode = control_result.m_last_subnode;
                            return result;
                        }

                        // nested contents from AST perspective
                        if (control_result.m_last_subnode != nullptr) {
                            auto container_result = parse_container(control_result.m_last_subnode->m_body,
                                                                    it, trim_left_next_text_node);
                            loop = container_result.m_block_continue;
                            last_subnode = container_result.m_last_subnode;
                            provide_last_if_subnode = container_result.m_means == YieldResultMeansType::ELSE;
                            it = container_result.m_it;
                        }
                    }
                    --it;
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
    return ParseContainerResult(m_tokens.end());
}

std::unique_ptr<ContainerNode> Parser::parse() {
    Position begin;
    std::unique_ptr<ContainerNode> root;
    try {
        root = std::make_unique<ContainerNode>(m_logger, begin);
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(begin, e.what());
    }
    bool trim = false;
    auto result = parse_container(root->m_body, m_tokens.begin(), trim);
    if (result.m_it != m_tokens.end()) {
        const Token& token = *(result.m_it->get());
        if (m_logger != nullptr) {
            m_logger->error("syntax error at {0}:{1} - probably unmatched end or else",
                            token.line(), token.start_column());
        }
        throw ParseException::parsing_error_syntax_error(Position::from_token(token));
    }
    return root;
}
