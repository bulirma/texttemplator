#ifndef _TEXTTEMPLATOR_TOKEN_H_
#define _TEXTTEMPLATOR_TOKEN_H_

#include <cmath>
#include <cstdint>
#include <ostream>
#include <string>

#include "texttemplator/Alias.h"
#include "texttemplator/lexer/TokenType.h"



class Token {
    friend std::ostream& operator<<(std::ostream& stream, const Token& token);
protected:
    TokenType m_type;
    ts_t m_line;
    ts_t m_start_column;
public:
    Token(TokenType type, ts_t line, ts_t start_column);

    inline TokenType type() const { return m_type; }
    inline ts_t line() const { return m_line; }
    inline ts_t start_column() const { return m_start_column; }
};

class TextContentToken: public Token {
    using Token::Token;

    friend std::ostream& operator<<(std::ostream& stream, const Token& token);
private:
    std::string m_text;
public:
    TextContentToken(TokenType type, ts_t line, ts_t start_column, const std::string& text);
    TextContentToken(TokenType type, ts_t line, ts_t start_column, std::string&& text);

    inline const std::string& text() const { return m_text; }
};

class BoolLitToken: public Token {
    using Token::Token;

    friend std::ostream& operator<<(std::ostream& stream, const Token& token);
private:
    bool m_value;
public:
    BoolLitToken(ts_t line, ts_t start_column, bool value);

    inline bool value() const { return m_value; }
};

class IntLitToken: public Token {
    using Token::Token;

    friend std::ostream& operator<<(std::ostream& stream, const Token& token);
private:
    std::int64_t m_value;
public:
    IntLitToken(ts_t line, ts_t start_column, std::int64_t value);

    inline std::int64_t value() const { return m_value; }
};

class FloatLitToken: public Token {
    using Token::Token;

    friend std::ostream& operator<<(std::ostream& stream, const Token& token);
private:
    std::double_t m_value;
public:
    FloatLitToken(ts_t line, ts_t start_column, std::double_t value);

    inline std::double_t value() const { return m_value; }
};

#endif // !_TEXTTEMPLATOR_TOKEN_H_
