#include "texttemplator/lexer/TemplateDirectives.h"

TemplateDirectives::TemplateDirectives():
    block_start_(DEFAULT_BLOCK_START_DIRECTIVE),
    block_end_(DEFAULT_BLOCK_END_DIRECTIVE),
    expression_start_(DEFAULT_EXPRESSION_START_DIRECTIVE),
    expression_end_(DEFAULT_EXPRESSION_END_DIRECTIVE),
    comment_start_(DEFAULT_COMMENT_START_DIRECTIVE),
    comment_end_(DEFAULT_COMMENT_END_DIRECTIVE) {}

void TemplateDirectives::set_block_directive(const std::string& block_start, const std::string& block_end) {
    block_start_ = block_start;
    block_end_ = block_end;
}

void TemplateDirectives::set_block_directive(std::string&& block_start, std::string&& block_end) {
    block_start_ = block_start;
    block_end_ = block_end;
}

void TemplateDirectives::set_expression_directive(const std::string& expression_start, const std::string& expression_end) {
    expression_start_ = expression_start;
    expression_end_ = expression_end;
}

void TemplateDirectives::set_expression_directive(std::string&& expression_start, std::string&& expression_end) {
    expression_start_ = expression_start;
    expression_end_ = expression_end;
}

void TemplateDirectives::set_comment_directive(const std::string& comment_start, const std::string& comment_end) {
    comment_start_ = comment_start;
    comment_end_ = comment_end;
}

void TemplateDirectives::set_comment_directive(std::string&& comment_start, std::string&& comment_end) {
    comment_start_ = comment_start;
    comment_end_ = comment_end;
}
