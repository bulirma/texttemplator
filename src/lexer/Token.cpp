#include "texttemplator/lexer/Token.h"


Token::Token(TokenType type, std::size_t line, std::size_t start_column): 
    m_type(type), m_line(line), m_start_column(start_column) {}

TextContentToken::TextContentToken(TokenType type,
                                   std::size_t line,
                                   std::size_t start_column,
                                   const std::string& text):
    Token(type, line, start_column), m_text(text) {}

TextContentToken::TextContentToken(TokenType type,
                                   std::size_t line,
                                   std::size_t start_column,
                                   std::string&& text):
    Token(type, line, start_column), m_text(std::move(text)) {}

BoolLitToken::BoolLitToken(std::size_t line, std::size_t start_column, bool value):
    Token(TokenType::BOOL_LIT, line, start_column), m_value(value) {}

IntLitToken::IntLitToken(std::size_t line, std::size_t start_column, std::int64_t value):
    Token(TokenType::INT_LIT, line, start_column), m_value(value) {}

FloatLitToken::FloatLitToken(std::size_t line, std::size_t start_column, std::double_t value):
    Token(TokenType::FLOAT_LIT, line, start_column), m_value(value) {}

std::ostream& operator<<(std::ostream& stream, const Token& token) {
    stream << "< type: " << TokenTypeRepr[static_cast<std::size_t>(token.m_type)];
    stream << ", line: " << token.m_line << ", column: " << token.m_start_column;
    if (token.m_type == TokenType::TEXT ||
        token.m_type == TokenType::STRING_LIT || 
        token.m_type == TokenType::IDENTIFIER) {
        const TextContentToken* text_token = static_cast<const TextContentToken*>(&token);
        stream << ", text: " << text_token->m_text;
    }
    else if (token.m_type == TokenType::BOOL_LIT) {
        const BoolLitToken* bool_token = static_cast<const BoolLitToken*>(&token);
        stream << ", value: " << bool_token->m_value;
    }
    else if (token.m_type == TokenType::INT_LIT) {
        const IntLitToken* int_token = static_cast<const IntLitToken*>(&token);
        stream << ", value: " << int_token->m_value;
    }
    else if (token.m_type == TokenType::FLOAT_LIT) {
        const FloatLitToken* float_token = static_cast<const FloatLitToken*>(&token);
        stream << ", value: " << float_token->m_value;
    }
    stream  << " >";
    return stream;
}
