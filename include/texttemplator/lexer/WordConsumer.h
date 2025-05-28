#ifndef _TEXTTEMPLATOR_WORD_CONSUMER_H_
#define _TEXTTEMPLATOR_WORD_CONSUMER_H_


#include <array>
#include <string>
#include <string_view>
#include <utility>

#include "texttemplator/Alias.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/Consumer.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/lexer/TokenType.h"


// for parsing keywords or multi-character operators
class WordConsumer: Consumer {
    using Consumer::Consumer;

private:
    constexpr static std::array<std::pair<std::string_view, TokenType>, 21> text_tokens = {
        std::make_pair(std::string_view(NOT_OP),        TokenType::NOT_OP),
        std::make_pair(std::string_view(AND_OP),        TokenType::AND_OP),
        std::make_pair(std::string_view(OR_OP),         TokenType::OR_OP),
        std::make_pair(std::string_view(IF),            TokenType::IF),
        std::make_pair(std::string_view(ELSE),          TokenType::ELSE),
        std::make_pair(std::string_view(FOR),           TokenType::FOR),
        std::make_pair(std::string_view(BREAK),         TokenType::BREAK),
        std::make_pair(std::string_view(CONTINUE),      TokenType::CONTINUE),
        std::make_pair(std::string_view(END),           TokenType::END),
        std::make_pair(std::string_view(NIL),           TokenType::NIL),
        std::make_pair(std::string_view(NAN_LIT),       TokenType::FLOAT_NAN),
        std::make_pair(std::string_view(INF),           TokenType::FLOAT_INF),
        std::make_pair(std::string_view(EQ_OP),         TokenType::EQ_OP),
        std::make_pair(std::string_view(NEQ_OP),        TokenType::NEQ_OP),
        std::make_pair(std::string_view(LEQ_OP),        TokenType::LEQ_OP),
        std::make_pair(std::string_view(GEQ_OP),        TokenType::GEQ_OP),
        std::make_pair(std::string_view(NOT_MATCH_OP),  TokenType::NOT_MATCH_OP),
        std::make_pair(std::string_view(INT_DIV_OP),    TokenType::INT_DIV_OP),
        std::make_pair(std::string_view(COMMENT),       TokenType::COMMENT_LINE),
        std::make_pair(std::string_view(FALSE),         TokenType::BOOL_LIT),
        std::make_pair(std::string_view(TRUE),          TokenType::BOOL_LIT)
    };

public:
    WordConsumer(token_list_t* token_list_ptr, const std::string& text, logger_ptr_t logger);

    TokenType consume(TextPosition& position) override;
};


#endif // !_TEXTTEMPLATOR_WORD_CONSUMER_H_
