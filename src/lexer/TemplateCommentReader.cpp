#include "texttemplator/lexer/TemplateCommentReader.h"
#include "texttemplator/lexer/Common.h"

TemplateCommentReader::TemplateCommentReader(Position& position,
                       std::vector<std::unique_ptr<Token>>* token_list_ptr,
                       const std::string& text,
                       const std::string& comment_block_end):
    m_position(position), m_token_list_ptr(token_list_ptr), m_text(text), m_comment_end(comment_block_end) {}

Environment TemplateCommentReader::read() {
}
