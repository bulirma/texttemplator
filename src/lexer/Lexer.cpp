#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <utility>

#include "texttemplator/Alias.h"
#include "texttemplator/lexer/Lexer.h"
#include "texttemplator/lexer/TemplateCommentReader.h"
#include "texttemplator/lexer/TextReader.h"
#include "texttemplator/lexer/ControlReader.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenType.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/Util.h"


Lexer::Lexer(const TemplateDirectives& template_directives, logger_ptr_t logger):
    m_template_directives(template_directives), m_token_list(), m_logger(logger) {}

void Lexer::tokenize(const std::string& texttemplate_text) {
    TextPosition position;
    TextReader text_reader(position, m_token_list.get(), texttemplate_text, m_logger,
                           m_template_directives.comment_start(),
                           m_template_directives.block_start(),
                           m_template_directives.expression_start());
    TemplateCommentReader comment_reader(position, m_token_list.get(), texttemplate_text, m_logger,
                                         m_template_directives.comment_end());
    ControlReader control_reader(position, m_token_list.get(), texttemplate_text, m_logger,
                                 m_template_directives.block_end(),
                                 m_template_directives.expression_end());
    

    Environment environment = Environment::TEXT;
    
    while (environment != Environment::EOS) {
        switch (environment) {
            case Environment::TEXT:
                //m_logger->info("");
                environment = text_reader.read();
                break;
            case Environment::TMPL_COMMENT:
                environment = comment_reader.read();
                break;
            case Environment::CONTROL:
                environment = control_reader.read();
                break;
            default:
                break;
        }

        // TODO: handle error
    }
}
