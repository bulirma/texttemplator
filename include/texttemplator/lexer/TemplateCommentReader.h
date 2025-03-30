#ifndef _TEXTTEMPLATOR_TEMPLATE_COMMENT_READER_H_
#define _TEXTTEMPLATOR_TEMPLATE_COMMENT_READER_H_

#include <memory>
#include <string>
#include <vector>

#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/Token.h"


class TemplateCommentReader {
private:
    Position& m_position;
    std::vector<std::unique_ptr<Token>>* m_token_list_ptr;
    const std::string& m_text;
    const std::string m_comment_end;

public:
    TemplateCommentReader(Position& position,
                          std::vector<std::unique_ptr<Token>>* token_list_ptr,
                          const std::string& text,
                          const std::string& comment_block_end);

    Environment read();
};


#endif // !_TEXTTEMPLATOR_TEMPLATE_COMMENT_READER_H_
