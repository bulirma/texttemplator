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
    std::string m_block_start;
    std::string m_block_end;
    std::string m_expression_start;
    std::string m_expression_end;
    std::string m_comment_start;
    std::string m_comment_end;
public:
    TemplateDirectives();
    void set_block_directive(const std::string& block_start, const std::string& block_end);
    void set_block_directive(std::string&& block_start, std::string&& block_end);
    void set_expression_directive(const std::string& expression_start, const std::string& expression_end);
    void set_expression_directive(std::string&& expression_start, std::string&& expression_end);
    void set_comment_directive(const std::string& comment_start, const std::string& commentend);
    void set_comment_directive(std::string&& comment_start, std::string&& commentend);
    inline std::string block_start() const {
        return m_block_start;
    }
    inline std::string block_end() const {
        return m_block_end;
    }
    inline std::string expression_start() const {
        return m_expression_start;
    }
    inline std::string expression_end() const {
        return m_expression_end;
    }
    inline std::string comment_start() const {
        return m_comment_start;
    }
    inline std::string comment_end() const {
        return m_comment_end;
    }
};

#endif // !_TEXTTEMPLATOR_TEMPLATEDIRECTIVES_H_
