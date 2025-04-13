#include <algorithm>
#include <memory>
#include <utility>

#include "texttemplator/ast/parser/Parser.h"
#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/ExprNode.h"
#include "texttemplator/ast/node/ForNode.h"
#include "texttemplator/ast/node/TextNode.h"
#include "texttemplator/ast/parser/ParseUtil.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"


Parser::Parser(const token_list_t& tokens, AssocArrVariable& memory):
    m_tokens(tokens), m_memory(memory), m_expression_parser(m_tokens, m_memory) {}

const_token_list_it_t Parser::parse_container(node_list_t& container, const_token_list_it_t begin,
                                              bool trim_left_next_text_node) {
    for (auto it = begin; it != m_tokens.end(); ++it) {
        switch (it->get()->type()) {
            case TokenType::TEXT: {
                const TextContentToken* token = static_cast<const TextContentToken*>(it->get());
                std::unique_ptr<TextNode> text_node = std::make_unique<TextNode>(token->text());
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
            case TokenType::TRIM_EXPR_OPEN:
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
    }
}

const_token_list_it_t Parser::parse_statements(node_list_t& container, const_token_list_it_t begin, bool is_control) {
    const_token_list_it_t end = find_control_block_end(m_tokens, begin);
    for (auto it = begin;;) {
        switch (it->get()->type()) {
            case TokenType::FOR:
                break;
            case TokenType::IF:
                break;
            default: // only sequence of expressions allowed
                break;
        }
    }
}

const_token_list_it_t Parser::parse_for(node_list_t& container, const_token_list_it_t begin, bool is_control) {
    const_token_list_it_t init_end = find_closest_token(m_tokens, begin + 1, TokenType::COMMA_DELIM);
    const_token_list_it_t condition_end = find_closest_token(m_tokens, init_end + 1, TokenType::COMMA_DELIM);
    const_token_list_it_t header_end = find_for_header_end(m_tokens, condition_end + 1);
    const_token_list_it_t step_end = find_closest_token_backwards(m_tokens, header_end - 1, TokenType::PARENTH_CLOSE);
    std::unique_ptr<ExprNode> init_node = m_expression_parser.parse(begin + 1, init_end);
    std::unique_ptr<ExprNode> condition_node = m_expression_parser.parse(init_end + 1, condition_end);
    std::unique_ptr<ExprNode> step_node = m_expression_parser.parse(condition_end + 1, step_end);
    std::unique_ptr<ForNode> for_node = std::make_unique<ForNode>(std::move(init_node),
                                                                  std::move(condition_node), 
                                                                  std::move(step_node));
    if (header_end->get()->type() != TokenType::BRACE_OPEN) {}
}

const_token_list_it_t Parser::parse_body(node_list_t& container, const_token_list_it_t begin) {
    switch (begin->get()->type()) {
        case TokenType::FOR:
            break;
        case TokenType::IF:
            break;
        default: // only sequence of expressions allowed
            break;
    }
}

void Parser::parse() {
}
