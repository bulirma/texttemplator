#include <memory>

#include "texttemplator/Alias.h"
#include "texttemplator/lexer/Lexer.h"
#include "texttemplator/lexer/TemplateCommentReader.h"
#include "texttemplator/lexer/TextReader.h"
#include "texttemplator/lexer/ControlReader.h"
#include "texttemplator/lexer/Common.h"


Lexer::Lexer(const TemplateDirectives& template_directives, logger_ptr_t logger, const std::string& newline):
    m_template_directives(template_directives), m_logger(logger), m_newline(newline) {}

std::unique_ptr<token_list_t> Lexer::tokenize(const std::string& texttemplate_text) {
    std::unique_ptr<token_list_t> token_list = std::make_unique<token_list_t>();

    TextPosition position;
    TextReader text_reader(position, token_list.get(), texttemplate_text, m_logger, m_newline,
                           m_template_directives.comment_start(),
                           m_template_directives.block_start(),
                           m_template_directives.expression_start());
    TemplateCommentReader comment_reader(position, token_list.get(), texttemplate_text, m_logger, m_newline,
                                         m_template_directives.comment_end());
    ControlReader control_reader(position, token_list.get(), texttemplate_text, m_logger, m_newline,
                                 m_template_directives.block_end(),
                                 m_template_directives.expression_end());
    

    Environment environment = Environment::TEXT;
    
    while (environment != Environment::EOS) {
        switch (environment) {
            case Environment::TEXT:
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
    }

    return token_list;
}
