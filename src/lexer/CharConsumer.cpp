#include "texttemplator/lexer/CharConsumer.h"
#include "texttemplator/lexer/TokenTextRepr.h"


CharConsumer::CharConsumer(token_list_t* token_list_ptr, const std::string& text, logger_ptr_t logger):
    Consumer(token_list_ptr, text, logger) {}

TokenType CharConsumer::consume(TextPosition& position) {
    for (const auto& text_token: CharConsumer::text_tokens) {
        if (m_text[position.m_index] == text_token.first) {
            m_token_list_ptr->push_back(std::make_unique<Token>(text_token.second,
                                                                position.m_line,
                                                                position.m_column));
            if (m_logger != nullptr) {
                m_logger->trace("found single char keyword (operator) {3} at {0} ({1}:{2})",
                                position.m_index, position.m_line, position.m_column,
                                TokenTypeRepr[static_cast<ts_t>(text_token.second)]);
            }
            ++position.m_index;
            ++position.m_column;
            return text_token.second;
        }
    }
    return TokenType::UNDEFINED;
}
