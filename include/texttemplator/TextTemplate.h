#ifndef _TEXTTEMPLATOR_TEXTTEMPLATE_H_
#define _TEXTTEMPLATOR_TEXTTEMPLATE_H_

#include <string>


#include "texttemplator/Context.h"
#include "texttemplator/lexer/TemplateDirectives.h"
#include "texttemplator/lexer/Lexer.h"

class TextTemplate {
private:
    Lexer tokenizer_;

    std::string text_template_text_;
public:
    TextTemplate(const std::string& text_template);
    TextTemplate(const std::string& text_template, const TemplateDirectives& directives);
    //TextTemplate(std::string&& text_template);
    //TextTemplate(std::string&& text_template, const TemplateDirectives& directives);

    void execute(Context& context);
};

#endif // !_TEXTTEMPLATOR_TEXTTEMPLATE_H_
