#ifndef _TEXTTEMPLATOR_TEMPLATE_COMMENT_READER_H_
#define _TEXTTEMPLATOR_TEMPLATE_COMMENT_READER_H_

#include <string>

#include "texttemplator/Alias.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/Reader.h"


class TemplateCommentReader: public Reader {
private:
    const std::string m_comment_end;
    const std::string m_trim_comment_end;

    std::tuple<TokenType, ts_t> search_token(TextPosition& position) override;

public:
    TemplateCommentReader(TextPosition& position,
                          token_list_t* token_list_ptr,
                          const std::string& text,
                          logger_ptr_t logger,
                          const std::string& newline,
                          const std::string& comment_block_end);

    Environment read() override;
};


#endif // !_TEXTTEMPLATOR_TEMPLATE_COMMENT_READER_H_
