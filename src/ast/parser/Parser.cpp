#include <memory>

#include "texttemplator/ast/parser/Parser.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"


Parser::Parser(const token_list_t& tokens, AssocArrVariable& memory): m_tokens(tokens), m_memory(memory) {}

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

void Parser::parse() {
    
}
