#ifndef _TEXTTEMPLATOR_TEMPLATE_COMMENT_READER_H_
#define _TEXTTEMPLATOR_TEMPLATE_COMMENT_READER_H_

#include <memory>
#include <string>
#include <vector>

#include "texttemplator/Alias.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/Reader.h"
#include "texttemplator/lexer/Token.h"


class TemplateCommentReader: public Reader {
    using Reader::Reader;
    //using Reader::is_token_at;
    //using Reader::consume_token;

private:
    const std::string m_comment_end;
    const std::string m_trim_comment_end;

    std::tuple<TokenType, ts_t> search_token(TextPosition& position) override;

public:
    TemplateCommentReader(TextPosition& position,
                          token_list_t* token_list_ptr,
                          const std::string& text,
                          logger_ptr_t logger,
                          const std::string& comment_block_end);

    Environment read() override;
};


#endif // !_TEXTTEMPLATOR_TEMPLATE_COMMENT_READER_H_
