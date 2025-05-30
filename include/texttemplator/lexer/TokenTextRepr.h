#ifndef _TEXTTEMPLATOR_TOKEN_TEXT_REPR_H_
#define _TEXTTEMPLATOR_TOKEN_TEXT_REPR_H_

#include <array>
#include <cstddef>
#include <string_view>

#include "texttemplator/lexer/TokenType.h"

constexpr char NOT_OP[]             = "not";
constexpr char AND_OP[]             = "and";
constexpr char OR_OP[]              = "or";
constexpr char IF[]                 = "if";
constexpr char ELSE[]               = "else";
constexpr char FOR[]                = "for";
constexpr char BREAK[]              = "break";
constexpr char CONTINUE[]           = "continue";
constexpr char END[]                = "end";
constexpr char TRUE[]               = "true";
constexpr char FALSE[]              = "false";
constexpr char NIL[]                = "nil";
constexpr char NAN_LIT[]            = "nan";
constexpr char INF[]                = "inf";

#if defined(_WIN32) || defined(_WIN64)
constexpr char NEWLINE[]       = "\r\n";
#else
constexpr char NEWLINE[]       = "\n";
#endif

constexpr char EQ_OP[]                  = "==";
constexpr char NEQ_OP[]                 = "!=";
constexpr char LEQ_OP[]                 = "<=";
constexpr char GEQ_OP[]                 = ">=";
constexpr char NOT_MATCH_OP[]           = "!~";
constexpr char INT_DIV_OP[]             = "//";
constexpr char COMMENT[]                = "--";


constexpr char SINGLE_QUOT_MARK_CHAR    = '\'';
constexpr char BACKSLASH_CHAR           = '\\';
constexpr char UNDERSCORE_CHAR          = '_';
constexpr char DOT_CHAR                 = '.';
constexpr char EQUALITY_MARK_CHAR       = '=';
constexpr char PLUS_CHAR                = '+';
constexpr char MINUS_CHAR               = '-';
constexpr char STAR_CHAR                = '*';
constexpr char SLASH_CHAR               = '/';
constexpr char EXCLAMANTION_MARK_CHAR   = '!';
constexpr char TILDE_CHAR               = '~';
constexpr char PERCENT_CHAR             = '%';
constexpr char LT_CHAR                  = '<';
constexpr char GT_CHAR                  = '>';
constexpr char HASH_CHAR                = '#';
constexpr char COMMA_CHAR               = ',';
constexpr char COLON_CHAR               = ':';
constexpr char PARENTHESIS_OPEN_CHAR    = '(';
constexpr char PARENTHESIS_CLOSE_CHAR   = ')';
constexpr char BRACKET_OPEN_CHAR        = '[';
constexpr char BRACKET_CLOSE_CHAR       = ']';
constexpr char BRACE_OPEN_CHAR          = '{';
constexpr char BRACE_CLOSE_CHAR         = '}';

//constexpr std::size_t NEWLINE_LENGTH    = sizeof(NEWLINE) / sizeof(char);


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
    "NEWLINE",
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
    "NOT_MATCH_OP",
    "NOT_OP",
    "AND_OP",
    "OR_OP",
    "INT_LIT",
    "FLOAT_LIT",
    "STRING_LIT",
    "BOOL_LIT",
    "FLOAT_NAN",
    "FLOAT_INF",
    "IF",
    "ELSE",
    "FOR",
    "BREAK",
    "CONTINUE",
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


#endif // !_TEXTTEMPLATOR_TOKEN_TEXT_REPR_H_
