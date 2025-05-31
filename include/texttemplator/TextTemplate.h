#ifndef _TEXTTEMPLATOR_TEXTTEMPLATE_H_
#define _TEXTTEMPLATOR_TEXTTEMPLATE_H_


#include <ostream>
#include <string>


#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/ContainerNode.h"
#include "texttemplator/lexer/TemplateDirectives.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/variable/Memory.h"


class TextTemplate {
private:
    std::shared_ptr<Memory> m_memory;
    logger_ptr_t m_logger;
    std::unique_ptr<ContainerNode> m_template_root;

public:
    TextTemplate(logger_ptr_t logger = nullptr);

    void parse(const std::string& text_template, const TemplateDirectives& directives,
               const std::string& newline = NEWLINE);
    void parse(const std::string& text_template, const std::string& newline = NEWLINE);
    
    std::optional<bool> get_bool(const std::string& name);
    void set_bool(const std::string& name, bool value);

    std::optional<i64_t> get_int(const std::string& name);
    void set_int(const std::string& name, i64_t value);

    std::optional<dbl_t> get_float(const std::string& name);
    void set_float(const std::string& name, dbl_t value);

    std::optional<std::string> get_str(const std::string& name);
    void set_str(const std::string& name, const std::string& value);

    //std::optional<bool> get_bool(const std::string&& name);
    //void set_bool(const std::string&& name, bool value);

    //std::optional<i64_t> get_int(const std::string&& name);
    //void set_int(const std::string&& name, i64_t value);

    //std::optional<dbl_t> get_float(const std::string&& name);
    //void set_float(const std::string&& name, dbl_t value);

    //std::optional<std::string> get_str(const std::string&& name);
    //void set_str(const std::string&& name, const std::string& value);
    
    void print_AST(std::ostream& os) const;

    std::string eval();
};

#endif // !_TEXTTEMPLATOR_TEXTTEMPLATE_H_
