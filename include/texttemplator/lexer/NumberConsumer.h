#ifndef _TEXTTEMPLATOR_NUMBER_CONSUMER_H_
#define _TEXTTEMPLATOR_NUMBER_CONSUMER_H_

#include "texttemplator/Alias.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/Consumer.h"
#include "texttemplator/lexer/TokenType.h"


// for parsing keywords or multi-character operators
class NumberConsumer: Consumer {
    using Consumer::Consumer;

    // can only return non-negative number
    // negative number means there is no number
    // sets flag if floating part follows
    i64_t parse_int(Position& position, bool& is_float);

    // same, parse only the floating part
    dbl_t parse_decimal(Position& position, i64_t int_part);

public:
    NumberConsumer(token_list_t* token_list_ptr, const std::string& text);

    TokenType consume(Position& position) override;
};


#endif // !_TEXTTEMPLATOR_NUMBER_CONSUMER_H_
