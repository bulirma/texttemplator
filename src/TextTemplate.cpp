#include "texttemplator/TextTemplate.h"

#include <iostream>


TextTemplate::TextTemplate(const std::string& text_template):
    tokenizer_(TemplateDirectives()), text_template_text_(text_template) {}

TextTemplate::TextTemplate(const std::string& text_template, const TemplateDirectives& directives):
    tokenizer_(directives), text_template_text_(text_template) {}


void TextTemplate::execute(Context& context) {
    tokenizer_.tokenize(text_template_text_);
    text_template_text_.clear();
    //std::cout << tokenizer_;
}
