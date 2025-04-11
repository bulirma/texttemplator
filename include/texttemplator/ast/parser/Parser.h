#ifndef _TEXTTEMPLATOR_PARSER_H_
#define _TEXTTEMPLATOR_PARSER_H_


#include "texttemplator/Alias.h"
#include "texttemplator/lexer/TokenType.h"
#include "texttemplator/variable/AssocArrVariable.h"

class Parser {
private:
    const token_list_t& m_tokens;
    AssocArrVariable& m_memory;

public:
    Parser(const token_list_t& tokens, AssocArrVariable& memory);

    static const_token_list_it_t find_block_end(const token_list_t& tokens,
                                                const_token_list_it_t begin,
                                                TokenType token_type);

    void parse();

};

#endif // !_TEXTTEMPLATOR_PARSER_H_
