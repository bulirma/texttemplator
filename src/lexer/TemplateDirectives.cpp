#include "texttemplator/lexer/TemplateDirectives.h"

TemplateDirectives::TemplateDirectives():
    m_block_start(DEFAULT_BLOCK_START_DIRECTIVE),
    m_block_end(DEFAULT_BLOCK_END_DIRECTIVE),
    m_expression_start(DEFAULT_EXPRESSION_START_DIRECTIVE),
    m_expression_end(DEFAULT_EXPRESSION_END_DIRECTIVE),
    m_comment_start(DEFAULT_COMMENT_START_DIRECTIVE),
    m_comment_end(DEFAULT_COMMENT_END_DIRECTIVE) {}

void TemplateDirectives::set_block_directive(const std::string& block_start, const std::string& block_end) {
    m_block_start = block_start;
    m_block_end = block_end;
}

void TemplateDirectives::set_block_directive(std::string&& block_start, std::string&& block_end) {
    m_block_start = block_start;
    m_block_end = block_end;
}

void TemplateDirectives::set_expression_directive(const std::string& expression_start, const std::string& expression_end) {
    m_expression_start = expression_start;
    m_expression_end = expression_end;
}

void TemplateDirectives::set_expression_directive(std::string&& expression_start, std::string&& expression_end) {
    m_expression_start = expression_start;
    m_expression_end = expression_end;
}

void TemplateDirectives::set_comment_directive(const std::string& comment_start, const std::string& comment_end) {
    m_comment_start = comment_start;
    m_comment_end = comment_end;
}

void TemplateDirectives::set_comment_directive(std::string&& comment_start, std::string&& comment_end) {
    m_comment_start = comment_start;
    m_comment_end = comment_end;
}
