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
    TokenType type_;
    std::size_t line_;
    std::size_t start_column_;
public:
    Token(TokenType type, std::size_t line, std::size_t start_column);
};

class TextContentToken: public Token {
    using Token::Token;

    friend std::ostream& operator<<(std::ostream& stream, const Token& token);
private:
    std::string text_;
public:
    TextContentToken(TokenType type, std::size_t line, std::size_t start_column, const std::string& text);
    TextContentToken(TokenType type, std::size_t line, std::size_t start_column, std::string&& text);
};

class BoolLitToken: public Token {
    using Token::Token;

    friend std::ostream& operator<<(std::ostream& stream, const Token& token);
private:
    bool value_;
public:
    BoolLitToken(std::size_t line, std::size_t start_column, bool value);
};

class IntLitToken: public Token {
    using Token::Token;

    friend std::ostream& operator<<(std::ostream& stream, const Token& token);
private:
    std::int64_t value_;
public:
    IntLitToken(std::size_t line, std::size_t start_column, std::int64_t value);
};

class FloatLitToken: public Token {
    using Token::Token;

    friend std::ostream& operator<<(std::ostream& stream, const Token& token);
private:
    std::double_t value_;
public:
    FloatLitToken(std::size_t line, std::size_t start_column, std::double_t value);
};

#endif // !_TEXTTEMPLATOR_TOKEN_H_
