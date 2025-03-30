#ifndef _TEXTTEMPLATOR_TEXT_READER_H_
#define _TEXTTEMPLATOR_TEXT_READER_H_


#include "texttemplator/lexer/CharConsumer.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/NumberConsumer.h"
#include "texttemplator/lexer/Reader.h"
#include "texttemplator/lexer/WordConsumer.h"


class ControlReader: Reader {
    using Reader::Reader;
    using Reader::is_token_at;
    using Reader::consume_token;

private:
    const std::string m_control_end;
    const std::string m_expression_end;
    const std::string m_trim_control_end;
    const std::string m_trim_expression_end;
    const WordConsumer m_word_consumer;
    const CharConsumer m_char_consumer;
    const NumberConsumer m_number_consumer;

    bool consume_end(Position& position);
    void consume_white_space(Position& position);
    void consume_line(Position& position);
    bool consume_string(Position& position);

public:
    ControlReader(Position& position,
                  std::vector<std::unique_ptr<Token>>* token_list_ptr,
                  const std::string& text,
                  const std::string& control_block_end,
                  const std::string& expression_end);

    Environment read() override;
};


#endif // !_TEXTTEMPLATOR_TEXT_READER_H_
