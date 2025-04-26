#ifndef _TEXTTEMPLATOR_TOKENIZER_H_
#define _TEXTTEMPLATOR_TOKENIZER_H_

#include <cmath>
#include <memory>
#include <spdlog/logger.h>
#include <string>

#include "texttemplator/Alias.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TemplateDirectives.h"


class Lexer {
private:
    const TemplateDirectives& m_template_directives;
    std::unique_ptr<token_list_t> m_token_list;
    logger_ptr_t m_logger;

public:
    Lexer(const TemplateDirectives& template_directives, logger_ptr_t logger = nullptr);

    void tokenize(const std::string& text_template_text);

    inline std::unique_ptr<token_list_t> token_list() {
        return std::move(m_token_list);
    }
};


#endif // _TEXTTEMPLATOR_TOKENIZER_H_
