#ifndef _TEXTTEMPLATOR_TEXT_READER_H_
#define _TEXTTEMPLATOR_TEXT_READER_H_


#include <memory>
#include <string>
#include <tuple>
#include <vector>

#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"


class TextReader {
private:
    Position& m_position;
    std::vector<std::unique_ptr<Token>>* m_token_list_ptr;
    const std::string& m_text;
    const std::string m_comment_start;
    const std::string m_control_start;
    const std::string m_expression_start;

    std::size_t is_token_at(const std::string& token_text, std::size_t index);
    void consume_token(Position& position, TokenType type, std::size_t length);
    std::tuple<TokenType, std::size_t> search_token(Position& position);

public:
    TextReader(Position& position,
               std::vector<std::unique_ptr<Token>>* token_list_ptr,
               const std::string& text,
               const std::string& comment_block_start,
               const std::string& control_block_start,
               const std::string& expression_start);

    Environment read();
};


#endif // !_TEXTTEMPLATOR_TEXT_READER_H_
