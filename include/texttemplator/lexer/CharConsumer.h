#ifndef _TEXTTEMPLATOR_CHAR_CONSUMER_H_
#define _TEXTTEMPLATOR_CHAR_CONSUMER_H_


#include <array>
#include <string>
#include <string_view>
#include <utility>

#include "texttemplator/Alias.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/Consumer.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/lexer/TokenType.h"


// for parsing single character operators
class CharConsumer: Consumer {
    using Consumer::Consumer;

private:
    constexpr static std::array<std::pair<char, TokenType>, 19> text_tokens = {
        std::make_pair(EQUALITY_MARK_CHAR, TokenType::ASSIGNMENT_OP),
        std::make_pair(PLUS_CHAR, TokenType::SUM_OP),
        std::make_pair(MINUS_CHAR, TokenType::SUBT_OP),
        std::make_pair(STAR_CHAR, TokenType::MULT_OP),
        std::make_pair(SLASH_CHAR, TokenType::DIV_OP),
        std::make_pair(PERCENT_CHAR, TokenType::MODULO_OP),
        std::make_pair(EXCLAMANTION_MARK_CHAR, TokenType::NOT_OP),
        std::make_pair(TILDE_CHAR, TokenType::MATCH_OP),
        std::make_pair(LT_CHAR, TokenType::LT_OP),
        std::make_pair(GT_CHAR, TokenType::GT_OP),
        std::make_pair(HASH_CHAR, TokenType::LENGTH_OP),
        std::make_pair(COMMA_CHAR, TokenType::COMMA_DELIM),
        std::make_pair(COLON_CHAR, TokenType::COLON_DELIM),
        std::make_pair(PARENTHESIS_OPEN_CHAR, TokenType::PARENTH_OPEN),
        std::make_pair(PARENTHESIS_CLOSE_CHAR, TokenType::PARENTH_CLOSE),
        std::make_pair(BRACKET_OPEN_CHAR, TokenType::BRACKET_OPEN),
        std::make_pair(BRACKET_CLOSE_CHAR, TokenType::BRACKET_CLOSE),
        std::make_pair(BRACE_OPEN_CHAR, TokenType::BRACE_OPEN),
        std::make_pair(BRACE_CLOSE_CHAR, TokenType::BRACE_CLOSE),
    };

public:
    CharConsumer(token_list_t* token_list_ptr, const std::string& text, logger_ptr_t logger);

    TokenType consume(TextPosition& position) override;
};


#endif // !_TEXTTEMPLATOR_CHAR_CONSUMER_H_
