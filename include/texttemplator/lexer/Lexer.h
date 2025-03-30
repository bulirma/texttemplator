#ifndef _TEXTTEMPLAT0R_TOKENIZER_H_
#define _TEXTTEMPLAT0R_TOKENIZER_H_

#include <cmath>
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "texttemplator/lexer/TemplateDirectives.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"


//struct TokenizationResult {
//private:
//    std::size_t m_line;
//    std::size_t m_column;
//
//    bool m_success;
//public:
//    TokenizationResult();
//    TokenizationResult(std::size_t line, std::size_t column);
//
//    inline bool success() { return m_success; }
//    inline std::size_t line() { return m_line; }
//    inline std::size_t column() { return m_column; }
//};

union number_result {
    std::int64_t int_value;
    std::double_t float_value;
};

class Lexer {
private:
    bool m_log;
    const TemplateDirectives m_template_directives;
    std::unique_ptr<std::vector<std::unique_ptr<Token>>> m_token_list;

public:
    Lexer(const TemplateDirectives& template_directives, bool log = false);
    Lexer(TemplateDirectives&& template_directives, bool log = false);

    void tokenize(const std::string& text_template_text);
};

//class Lexer {
//    friend std::ostream& operator<<(std::ostream& stream, const Lexer& tokenizer);
//
//private:
//    const TemplateDirectives m_template_directives;
//    std::vector<std::unique_ptr<Token>> m_token_list;
//    std::size_t m_current_line;
//    std::size_t m_current_column;
//    Environment m_environment;
//
//    TokenType m_consume_special_operator(const std::string& text, std::size_t begin, std::size_t& end);
//    TokenType m_consume_number(const std::string& text, std::size_t begin, std::size_t& end, number_result& result);
//    TokenType m_consume_string(const std::string& text, std::size_t begin, std::size_t& end, std::string& result);
//    TokenType m_consume_identifier(const std::string& text, std::size_t begin, std::size_t& end, std::string& name);
//    TokenType m_consume_keyword(const std::string& text, std::size_t begin, std::size_t& end);
//    TokenType m_consume_control_block_end(const std::string& text, std::size_t begin, std::size_t& end);
//
//    void m_consume_white_space(const std::string& text, std::size_t begin, std::size_t& end);
//    void m_consume_comment_line(const std::string& text, std::size_t begin, std::size_t& end);
//
//    void m_consume_text_block(const std::string& text, std::size_t begin, std::size_t& end);
//    void m_consume_tmpl_comment_block(const std::string& text, std::size_t begin, std::size_t& end);
//
//    bool m_consume_control_block(const std::string& text, std::size_t begin, std::size_t& end);
//public:
//    Lexer(const TemplateDirectives& template_directives);
//    Lexer(TemplateDirectives&& template_directives);
//
//    TokenizationResult tokenize(const std::string& text_template_text);
//};

#endif // _TEXTTEMPLATER_TOKENIZER_H_
