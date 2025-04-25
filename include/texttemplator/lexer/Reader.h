#ifndef _TEXTTEMPLATOR_READER_H_
#define _TEXTTEMPLATOR_READER_H_


#include <cmath>
#include <memory>
#include <string>
#include <vector>

#include "texttemplator/Alias.h"
#include "texttemplator/Util.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/Token.h"


class Reader {
protected:
    TextPosition& m_position;
    token_list_t* m_token_list_ptr;
    const std::string& m_text;
    logger_ptr_t m_logger;

    ts_t is_token_at(const std::string& token_text, ts_t index) {
        ts_t supposive_end = index + token_text.size();
        if (supposive_end > m_text.size()) {
            return static_cast<ts_t>(0);
        }
        bool eq = substr_eq(token_text, m_text, index, supposive_end);
        return eq ? supposive_end - index : 0;
    }

    void consume_token(TextPosition& position, TokenType type, ts_t length) {
        m_token_list_ptr->push_back(std::make_unique<Token>(type, position.m_line, position.m_column));
        position.m_index += length;
        position.m_column += length;
    }

    virtual std::tuple<TokenType, ts_t> search_token(TextPosition& position) = 0;

public:
    Reader(TextPosition& position,
           std::vector<std::unique_ptr<Token>>* token_list_ptr,
           const std::string& text,
           logger_ptr_t logger):
        m_position(position), m_token_list_ptr(token_list_ptr), m_text(text), m_logger(logger) {}

    virtual ~Reader() {}

    virtual Environment read() = 0;
};


#endif // !_TEXTTEMPLATOR_READER_H_
