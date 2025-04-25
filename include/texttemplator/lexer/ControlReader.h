#ifndef _TEXTTEMPLATOR_CONTROL_READER_H_
#define _TEXTTEMPLATOR_CONTROL_READER_H_


#include "texttemplator/lexer/CharConsumer.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/NumberConsumer.h"
#include "texttemplator/lexer/Reader.h"
#include "texttemplator/lexer/WordConsumer.h"


class ControlReader: public Reader {
    using Reader::Reader;
    //using Reader::is_token_at;
    //using Reader::consume_token;

private:
    const std::string m_control_end;
    const std::string m_expression_end;
    const std::string m_trim_control_end;
    const std::string m_trim_expression_end;
    WordConsumer m_word_consumer;
    CharConsumer m_char_consumer;
    NumberConsumer m_number_consumer;

    bool consume_end(TextPosition& position);
    void consume_white_space(TextPosition& position);
    void consume_line(TextPosition& position);
    bool consume_string(TextPosition& position);
    bool consume_identifier(TextPosition& position);

    std::tuple<TokenType, ts_t> search_token([[maybe_unused]] TextPosition& position) override;

public:
    ControlReader(TextPosition& position,
                  std::vector<std::unique_ptr<Token>>* token_list_ptr,
                  const std::string& text,
                  logger_ptr_t logger,
                  const std::string& control_block_end,
                  const std::string& expression_end);

    Environment read() override;
};


#endif // !_TEXTTEMPLATOR_CONTROL_READER_H_
