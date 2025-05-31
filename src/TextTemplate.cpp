#include "texttemplator/TextTemplate.h"

#include <memory>

#include "texttemplator/Alias.h"
#include "texttemplator/lexer/Lexer.h"
#include "texttemplator/ast/parser/Parser.h"
#include "texttemplator/variable/BoolVariable.h"
#include "texttemplator/variable/FloatVariable.h"
#include "texttemplator/variable/IntVariable.h"
#include "texttemplator/variable/StrVariable.h"
#include "texttemplator/variable/Variable.h"

TextTemplate::TextTemplate(logger_ptr_t logger):
    m_memory(std::make_shared<Memory>()), m_logger(logger), m_template_root(nullptr) {}

void TextTemplate::parse(const std::string& text_template, const TemplateDirectives& directives,
                         const std::string& newline) {
    Lexer lexer(directives, m_logger, newline);
    auto token_list = lexer.tokenize(text_template);
    Parser parser(*token_list, m_memory, m_logger);
    m_template_root = parser.parse();
}

void TextTemplate::parse(const std::string& text_template, const std::string& newline) {
    parse(text_template, TemplateDirectives(), newline);
}

std::optional<bool> TextTemplate::get_bool(const std::string& name) {
    Variable* var = m_memory->get_var(name);
    if (var->type() == VarType::BOOL) {
        return dynamic_cast<BoolVariable*>(var)->value();
    }
    return std::nullopt;
}

void TextTemplate::set_bool(const std::string& name, bool value) {
    m_memory->new_bool_var(name, value);
}

std::optional<i64_t> TextTemplate::get_int(const std::string& name) {
    Variable* var = m_memory->get_var(name);
    if (var->type() == VarType::INT) {
        return dynamic_cast<IntVariable*>(var)->value();
    }
    return std::nullopt;
}

void TextTemplate::set_int(const std::string& name, i64_t value) {
    m_memory->new_int_var(name, value);
}

std::optional<dbl_t> TextTemplate::get_float(const std::string& name) {
    Variable* var = m_memory->get_var(name);
    if (var->type() == VarType::FLOAT) {
        return dynamic_cast<FloatVariable*>(var)->value();
    }
    return std::nullopt;
}

void TextTemplate::set_float(const std::string& name, dbl_t value) {
    m_memory->new_float_var(name, value);
}

std::optional<std::string> TextTemplate::get_str(const std::string& name) {
    Variable* var = m_memory->get_var(name);
    if (var->type() == VarType::STRING) {
        std::string value = dynamic_cast<StrVariable*>(var)->value();
        return value;
    }
    return std::nullopt;
}

void TextTemplate::set_str(const std::string& name, const std::string& value) {
    m_memory->new_str_var(name, value);
}

//std::optional<bool> TextTemplate::get_bool(const std::string&& name) {
//    std::string _name = std::move(name);
//    return get_bool(_name);
//}
//
//void TextTemplate::set_bool(const std::string&& name, bool value) {
//    std::string _name = std::move(name);
//    set_bool(_name, value);
//}
//
//std::optional<i64_t> TextTemplate::get_int(const std::string&& name) {
//    std::string _name = std::move(name);
//    return get_int(_name);
//}
//
//void TextTemplate::set_int(const std::string&& name, i64_t value) {
//    std::string _name = std::move(name);
//    set_int(_name, value);
//}
//
//std::optional<dbl_t> TextTemplate::get_float(const std::string&& name) {
//    std::string _name = std::move(name);
//    return get_float(_name);
//}
//
//void TextTemplate::set_float(const std::string&& name, dbl_t value) {
//    std::string _name = std::move(name);
//    set_float(_name, value);
//}
//
//std::optional<std::string> TextTemplate::get_str(const std::string&& name) {
//    std::string _name = std::move(name);
//    return get_str(_name);
//}
//
//void TextTemplate::set_str(const std::string&& name, const std::string& value) {
//    std::string _name = std::move(name);
//    set_str(_name, value);
//}

void TextTemplate::print_AST(std::ostream& os) const {
    m_template_root->print_tree(os);
}

std::string TextTemplate::eval() {
    std::string output;
    m_template_root->eval(output);
    return output;
}
