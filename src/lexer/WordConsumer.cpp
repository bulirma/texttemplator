#include "texttemplator/lexer/WordConsumer.h"

#include "texttemplator/Alias.h"
#include "texttemplator/Util.h"
#include "texttemplator/lexer/Consumer.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"


WordConsumer::WordConsumer(token_list_t* token_list_ptr, const std::string& text, logger_ptr_t logger):
    Consumer(token_list_ptr, text, logger) {}

TokenType WordConsumer::consume(TextPosition& position) {
    for (const auto& text_token: WordConsumer::text_tokens) {
        ts_t length = text_token.first.size();
        ts_t supposive_end = position.m_index + length;
        if (substr_eq(std::string(text_token.first), m_text, position.m_index, supposive_end)) {
            m_token_list_ptr->push_back(std::make_unique<Token>(text_token.second,
                                                                position.m_line,
                                                                position.m_column));
            position.m_index += length;
            position.m_column += length;
            return text_token.second;
        }
    }
    return TokenType::UNDEFINED;
}
