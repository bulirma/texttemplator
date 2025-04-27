#include "texttemplator/lexer/WordConsumer.h"

#include <memory>
#include <new>

#include "texttemplator/Alias.h"
#include "texttemplator/Util.h"
#include "texttemplator/exception/MemoryException.h"
#include "texttemplator/lexer/Consumer.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/lexer/TokenType.h"


WordConsumer::WordConsumer(token_list_t* token_list_ptr, const std::string& text, logger_ptr_t logger):
    Consumer(token_list_ptr, text, logger) {}

TokenType WordConsumer::consume(TextPosition& position) {
    try {
        for (const auto& text_token: WordConsumer::text_tokens) {
            ts_t length = text_token.first.size();
            ts_t supposive_end = position.m_index + length;
            if (substr_eq(std::string(text_token.first), m_text, position.m_index, supposive_end)) {
                if (text_token.second != TokenType::COMMENT_LINE) {
                    std::unique_ptr<Token>&& token = text_token.second == TokenType::BOOL_LIT ?
                        std::make_unique<BoolLitToken>(position.m_line, position.m_column, text_token.first == TRUE) :
                        std::make_unique<Token>(text_token.second, position.m_line, position.m_column);
                    m_token_list_ptr->push_back(std::move(token));
                    if (m_logger != nullptr) {
                        m_logger->trace("found keyword (operator) {3} at {0} ({1}:{2})",
                                        position.m_index, position.m_line, position.m_column,
                                        TokenTypeRepr[static_cast<ts_t>(text_token.second)]);
                    }
                }
                position.m_index += length;
                position.m_column += length;
                return text_token.second;
            }
        }
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(position, e.what());
    }
    return TokenType::UNDEFINED;
}
