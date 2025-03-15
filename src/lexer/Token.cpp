#include "texttemplator/lexer/Token.h"


Token::Token(TokenType type, std::size_t line, std::size_t start_column): 
    type_(type), line_(line), start_column_(start_column) {}

TextContentToken::TextContentToken(TokenType type,
                                   std::size_t line,
                                   std::size_t start_column,
                                   const std::string& text):
    Token(type, line, start_column), text_(text) {}

TextContentToken::TextContentToken(TokenType type,
                                   std::size_t line,
                                   std::size_t start_column,
                                   std::string&& text):
    Token(type, line, start_column), text_(std::move(text)) {}

BoolLitToken::BoolLitToken(std::size_t line, std::size_t start_column, bool value):
    Token(TokenType::BOOL_LIT, line, start_column), value_(value) {}

IntLitToken::IntLitToken(std::size_t line, std::size_t start_column, std::int64_t value):
    Token(TokenType::INT_LIT, line, start_column), value_(value) {}

FloatLitToken::FloatLitToken(std::size_t line, std::size_t start_column, std::double_t value):
    Token(TokenType::FLOAT_LIT, line, start_column), value_(value) {}

std::ostream& operator<<(std::ostream& stream, const Token& token) {
    stream << "< type: " << TokenTypeRepr[static_cast<std::size_t>(token.type_)];
    stream << ", line: " << token.line_ << ", column: " << token.start_column_;
    if (token.type_ == TokenType::TEXT ||
        token.type_ == TokenType::STRING_LIT || 
        token.type_ == TokenType::IDENTIFIER) {
        const TextContentToken* text_token = static_cast<const TextContentToken*>(&token);
        stream << ", text: " << text_token->text_;
    }
    else if (token.type_ == TokenType::BOOL_LIT) {
        const BoolLitToken* bool_token = static_cast<const BoolLitToken*>(&token);
        stream << ", value: " << bool_token->value_;
    }
    else if (token.type_ == TokenType::INT_LIT) {
        const IntLitToken* int_token = static_cast<const IntLitToken*>(&token);
        stream << ", value: " << int_token->value_;
    }
    else if (token.type_ == TokenType::FLOAT_LIT) {
        const FloatLitToken* float_token = static_cast<const FloatLitToken*>(&token);
        stream << ", value: " << float_token->value_;
    }
    stream  << " >";
    return stream;
}
