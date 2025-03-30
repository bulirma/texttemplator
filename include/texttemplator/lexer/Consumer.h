#ifndef _TEXTTEMPLATOR_CONSUMER_H_
#define _TEXTTEMPLATOR_CONSUMER_H_


#include "texttemplator/Alias.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"


class Consumer {
protected:
    token_list_t* m_token_list_ptr;
    const std::string& m_text;

public:
    Consumer(token_list_t* token_list_ptr, const std::string& text):
        m_token_list_ptr(token_list_ptr), m_text(text) {}
    
    virtual ~Consumer() {}

    virtual TokenType consume(Position& position) = 0;
};


#endif // !_TEXTTEMPLATOR_CONSUMER_H_
