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


enum class Environment { TEXT, TMPL_COMMENT, CONTROL };

struct TokenizationResult {
private:
    std::size_t line_;
    std::size_t column_;

    bool success_;
public:
    TokenizationResult();
    TokenizationResult(std::size_t line, std::size_t column);

    inline bool success() { return success_; }
    inline std::size_t line() { return line_; }
    inline std::size_t column() { return column_; }
};

union number_result {
    std::int64_t int_value;
    std::double_t float_value;
};

class Lexer {
    friend std::ostream& operator<<(std::ostream& stream, const Lexer& tokenizer);

private:
    const TemplateDirectives template_directives_;
    std::vector<std::unique_ptr<Token>> token_list_;
    std::size_t current_line_;
    std::size_t current_column_;
    Environment environment_;

    TokenType consume_special_operator_(const std::string& text, std::size_t begin, std::size_t& end);
    TokenType consume_number_(const std::string& text, std::size_t begin, std::size_t& end, number_result& result);
    TokenType consume_string_(const std::string& text, std::size_t begin, std::size_t& end, std::string& result);
    TokenType consume_identifier_(const std::string& text, std::size_t begin, std::size_t& end, std::string& name);
    TokenType consume_keyword_(const std::string& text, std::size_t begin, std::size_t& end);
    TokenType consume_control_block_end_(const std::string& text, std::size_t begin, std::size_t& end);

    void consume_white_space_(const std::string& text, std::size_t begin, std::size_t& end);
    void consume_comment_line_(const std::string& text, std::size_t begin, std::size_t& end);

    void consume_text_block_(const std::string& text, std::size_t begin, std::size_t& end);
    void consume_tmpl_comment_block_(const std::string& text, std::size_t begin, std::size_t& end);

    bool consume_control_block_(const std::string& text, std::size_t begin, std::size_t& end);
public:
    Lexer(const TemplateDirectives& template_directives);
    Lexer(TemplateDirectives&& template_directives);

    TokenizationResult tokenize(const std::string& text_template_text);
};

#endif // _TEXTTEMPLATER_TOKENIZER_H_
