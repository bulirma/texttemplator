#ifndef _TEXTTEMPLATOR_TEXT_READER_H_
#define _TEXTTEMPLATOR_TEXT_READER_H_


#include <memory>
#include <string>
#include <tuple>
#include <vector>

#include "texttemplator/Alias.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/Reader.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"


class TextReader: public Reader {
    //using Reader::Reader;
    //using Reader::is_token_at;
    //using Reader::consume_token;

private:
    const std::string m_comment_start;
    const std::string m_control_start;
    const std::string m_expression_start;
    const std::string m_trim_comment_start;
    const std::string m_trim_control_start;
    const std::string m_trim_expression_start;

    std::tuple<TokenType, ts_t> search_token(TextPosition& position) override;

public:
    TextReader(TextPosition& position,
               std::vector<std::unique_ptr<Token>>* token_list_ptr,
               const std::string& text,
               logger_ptr_t logger,
               const std::string& comment_block_start,
               const std::string& control_block_start,
               const std::string& expression_start);

    Environment read() override;
};


#endif // !_TEXTTEMPLATOR_TEXT_READER_H_
