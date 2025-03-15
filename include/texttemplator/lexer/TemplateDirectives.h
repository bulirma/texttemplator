#ifndef _TEXTTEMPLATOR_TEMPLATEDIRECTIVES_H_
#define _TEXTTEMPLATOR_TEMPLATEDIRECTIVES_H_

#include <string>


constexpr char DEFAULT_BLOCK_START_DIRECTIVE[] = "{[";
constexpr char DEFAULT_BLOCK_END_DIRECTIVE[] = "]}";
constexpr char DEFAULT_EXPRESSION_START_DIRECTIVE[] = "{{";
constexpr char DEFAULT_EXPRESSION_END_DIRECTIVE[] = "}}";
constexpr char DEFAULT_COMMENT_START_DIRECTIVE[] = "{#";
constexpr char DEFAULT_COMMENT_END_DIRECTIVE[] = "#}";

enum class DirectiveType { BLOCK, EXPRESSION, COMMENT };

struct TemplateDirectives {
private:
    std::string block_start_;
    std::string block_end_;
    std::string expression_start_;
    std::string expression_end_;
    std::string comment_start_;
    std::string comment_end_;
public:
    TemplateDirectives();
    void set_block_directive(const std::string& block_start, const std::string& block_end);
    void set_block_directive(std::string&& block_start, std::string&& block_end);
    void set_expression_directive(const std::string& expression_start, const std::string& expression_end);
    void set_expression_directive(std::string&& expression_start, std::string&& expression_end);
    void set_comment_directive(const std::string& comment_start, const std::string& comment_end);
    void set_comment_directive(std::string&& comment_start, std::string&& comment_end);
    inline std::string block_start() const {
        return block_start_;
    }
    inline std::string block_end() const {
        return block_end_;
    }
    inline std::string expression_start() const {
        return expression_start_;
    }
    inline std::string expression_end() const {
        return expression_end_;
    }
    inline std::string comment_start() const {
        return comment_start_;
    }
    inline std::string comment_end() const {
        return comment_end_;
    }
};

#endif // !_TEXTTEMPLATOR_TEMPLATEDIRECTIVES_H_
