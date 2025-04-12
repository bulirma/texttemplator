#include <algorithm>
#include <memory>
#include <utility>

#include "texttemplator/ast/parser/Parser.h"
#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/TextNode.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"


Parser::Parser(const token_list_t& tokens, AssocArrVariable& memory):
    m_tokens(tokens), m_memory(memory), m_expression_parser(m_tokens, m_memory) {}

const_token_list_it_t Parser::find_block_end(const token_list_t& tokens,
                                             const_token_list_it_t begin,
                                             TokenType token_type) {
    for (auto it = begin; it != tokens.end(); ++it) {
        if (it->get()->type() == token_type) {
            return it;
        }
    }
    return tokens.end();
}

void Parser::parse_container(container_stack_t& containers, const_token_list_it_t token_it) {
    ContainerNode* current_container_node = containers.top().get();
    node_list_t& current_container = current_container_node->m_body;
    if (token_it->get()->type() == TokenType::TEXT) {
        const TextContentToken* token = static_cast<const TextContentToken*>(token_it->get());
        std::unique_ptr<TextNode> text_node = std::make_unique<TextNode>(token->text());
        current_container.push_back(std::move(text_node));
    } else if (true) {
    }
}

void Parser::parse_for_header() {
}

void Parser::parse() {
    container_stack_t containers;
    containers.push(std::make_unique<ContainerNode>());
}
