#include "texttemplator/Alias.h"
#include "texttemplator/lexer/Token.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/lexer/TokenType.h"
#include <iostream>


Token::Token(TokenType type, ts_t line, ts_t start_column): 
    m_type(type), m_line(line), m_start_column(start_column) {}

TextContentToken::TextContentToken(TokenType type,
                                   ts_t line,
                                   ts_t start_column,
                                   const std::string& text):
    Token(type, line, start_column), m_text(text) {}

TextContentToken::TextContentToken(TokenType type,
                                   ts_t line,
                                   ts_t start_column,
                                   std::string&& text):
    Token(type, line, start_column), m_text(std::move(text)) {}

BoolLitToken::BoolLitToken(ts_t line, ts_t start_column, bool value):
    Token(TokenType::BOOL_LIT, line, start_column), m_value(value) {}

IntLitToken::IntLitToken(ts_t line, ts_t start_column, std::int64_t value):
    Token(TokenType::INT_LIT, line, start_column), m_value(value) {}

FloatLitToken::FloatLitToken(ts_t line, ts_t start_column, std::double_t value):
    Token(TokenType::FLOAT_LIT, line, start_column), m_value(value) {}

bool Token::operator==(const Token& other) const {
    if (type() != other.type()) { return false; }
    if (m_line != other.m_line || m_start_column != other.m_start_column) { return false; }
    switch (type()) {
        case TokenType::INT_LIT: {
            const IntLitToken& left = static_cast<const IntLitToken&>(*this);
            const IntLitToken& right = static_cast<const IntLitToken&>(other);
            return left.value() == right.value();
        }
        case TokenType::FLOAT_LIT: {
            const FloatLitToken& left = static_cast<const FloatLitToken&>(*this);
            const FloatLitToken& right = static_cast<const FloatLitToken&>(other);
            return fabs(left.value() - right.value()) < std::numeric_limits<dbl_t>::epsilon();
        }
        case TokenType::BOOL_LIT: {
            const BoolLitToken& left = static_cast<const BoolLitToken&>(*this);
            const BoolLitToken& right = static_cast<const BoolLitToken&>(other);
            return left.value() == right.value();
        }
        case TokenType::STRING_LIT:
        case TokenType::IDENTIFIER:
        case TokenType::TEXT: {
            const TextContentToken& left = static_cast<const TextContentToken&>(*this);
            const TextContentToken& right = static_cast<const TextContentToken&>(other);
            return left.text() == right.text();
        }
        default:
            return true;
    }
}

bool Token::operator!=(const Token& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& stream, const Token& token) {
    stream << "< type: " << TokenTypeRepr[static_cast<ts_t>(token.m_type)];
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
