#ifndef _TEXTTEMPLATOR_TOKEN_H_
#define _TEXTTEMPLATOR_TOKEN_H_

#include <array>
#include <cmath>
#include <cstdint>
#include <ostream>
#include <string>

#include "texttemplator/lexer/TokenType.h"


constexpr std::array<std::string_view, static_cast<std::size_t>(TokenType::UNDEFINED) + 1> TokenTypeRepr = {
    "TEXT",
    "BLOCK_OPEN",
    "BLOCK_CLOSE",
    "EXPR_OPEN",
    "EXPR_CLOSE",
    "TMPL_COMMENT_OPEN",
    "TMPL_COMMENT_CLOSE",
    "TRIM_BLOCK_OPEN",
    "TRIM_BLOCK_CLOSE",
    "TRIM_EXPR_OPEN",
    "TRIM_EXPR_CLOSE",
    "TRIM_TMPL_COMMENT_OPEN",
    "TRIM_TMPL_COMMENT_CLOSE",
    "IDENTIFIER",
    "ASSIGNMENT_OP",
    "SUM_OP",
    "MULT_OP",
    "SUBT_OP",
    "DIV_OP",
    "INT_DIV_OP",
    "MODULO_OP",
    "LENGTH_OP",
    "EQ_OP",
    "NEQ_OP",
    "LT_OP",
    "GT_OP",
    "LEQ_OP",
    "GEQ_OP",
    "MATCH_OP",
    "NOT_OP",
    "AND_OP",
    "OR_OP",
    "INT_LIT",
    "FLOAT_LIT",
    "STRING_LIT",
    "BOOL_LIT",
    "IF",
    "ELSE",
    "FOR",
    "IN",
    "END",
    "NIL",
    "PARENTH_OPEN",
    "PARENTH_CLOSE",
    "BRACKET_OPEN",
    "BRACKET_CLOSE",
    "BRACE_OPEN",
    "BRACE_CLOSE",
    "COMMA_DELIM",
    "COLON_DELIM",
    "COMMENT_LINE",
    "UNDEFINED"
};

class Token {
    friend std::ostream& operator<<(std::ostream& stream, const Token& token);
protected:
    TokenType m_type;
    std::size_t m_line;
    std::size_t m_start_column;
public:
    Token(TokenType type, std::size_t line, std::size_t start_column);

    inline TokenType type() const { return m_type; }
    inline std::size_t line() const { return m_line; }
    inline std::size_t start_column() const { return m_start_column; }
};

class TextContentToken: public Token {
    using Token::Token;

    friend std::ostream& operator<<(std::ostream& stream, const Token& token);
private:
    std::string m_text;
public:
    TextContentToken(TokenType type, std::size_t line, std::size_t start_column, const std::string& text);
    TextContentToken(TokenType type, std::size_t line, std::size_t start_column, std::string&& text);

    inline const std::string& text() const { return m_text; }
};

class BoolLitToken: public Token {
    using Token::Token;

    friend std::ostream& operator<<(std::ostream& stream, const Token& token);
private:
    bool m_value;
public:
    BoolLitToken(std::size_t line, std::size_t start_column, bool value);

    inline bool value() const { return m_value; }
};

class IntLitToken: public Token {
    using Token::Token;

    friend std::ostream& operator<<(std::ostream& stream, const Token& token);
private:
    std::int64_t m_value;
public:
    IntLitToken(std::size_t line, std::size_t start_column, std::int64_t value);

    inline std::int64_t value() const { return m_value; }
};

class FloatLitToken: public Token {
    using Token::Token;

    friend std::ostream& operator<<(std::ostream& stream, const Token& token);
private:
    std::double_t m_value;
public:
    FloatLitToken(std::size_t line, std::size_t start_column, std::double_t value);

    inline std::double_t value() const { return m_value; }
};

#endif // !_TEXTTEMPLATOR_TOKEN_H_
