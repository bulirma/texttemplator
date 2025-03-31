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


//TokenizationResult::TokenizationResult(): m_success(true) {}
//
//TokenizationResult::TokenizationResult(ts_t line, ts_t column):
//    m_line(line), m_column(column), m_success(false) {}

Lexer::Lexer(const TemplateDirectives& template_directives, bool log):
    m_log(log), m_template_directives(template_directives), m_token_list() {}

Lexer::Lexer(TemplateDirectives&& template_directives, bool log):
    m_log(log), m_template_directives(std::move(template_directives)), m_token_list() {}

void Lexer::tokenize(const std::string& texttemplate_text) {
    Position position;
    TextReader text_reader(position, m_token_list.get(), texttemplate_text,
                           m_template_directives.comment_start(),
                           m_template_directives.block_start(),
                           m_template_directives.expression_start());
    TemplateCommentReader comment_reader(position, m_token_list.get(), texttemplate_text,
                                         m_template_directives.comment_end());
    ControlReader control_reader(position, m_token_list.get(), texttemplate_text,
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

        // TODO: handle error
    }
}

//std::ostream& operator<<(std::ostream& stream, const Lexer& tokenizer) {
//    for (auto&& token: tokenizer.m_token_list) {
//        stream << *token << std::endl;
//    }
//    return stream;
//}
