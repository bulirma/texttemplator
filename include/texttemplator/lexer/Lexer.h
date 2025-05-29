#ifndef _TEXTTEMPLATOR_TOKENIZER_H_
#define _TEXTTEMPLATOR_TOKENIZER_H_

#include <memory>
#include <spdlog/logger.h>
#include <string>

#include "texttemplator/Alias.h"
#include "texttemplator/lexer/TemplateDirectives.h"


class Lexer {
private:
    const TemplateDirectives& m_template_directives;
    logger_ptr_t m_logger;
    const std::string m_newline;

public:
    Lexer(const TemplateDirectives& template_directives, logger_ptr_t logger, const std::string& newline);

    std::unique_ptr<token_list_t> tokenize(const std::string& text_template_text);
};


#endif // _TEXTTEMPLATOR_TOKENIZER_H_
