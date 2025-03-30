#ifndef _TEXTTEMPLATOR_TOKEN_TYPE_H_
#define _TEXTTEMPLATOR_TOKEN_TYPE_H_

constexpr char NOT_OP[]             = "not";
constexpr char AND_OP[]             = "and";
constexpr char OR_OP[]              = "or";
constexpr char IF[]                 = "if";
constexpr char ELSE[]               = "else";
constexpr char FOR[]                = "for";
constexpr char IN[]                 = "in";
constexpr char END[]                = "end";
constexpr char TRUE[]               = "true";
constexpr char FALSE[]              = "false";
constexpr char NIL[]                = "nil";

#if defined(_WIN32) || defined(_WIN64)
constexpr char NEWLINE[]       = "\r\n";
#else
constexpr char NEWLINE[]       = "\n";
#endif


constexpr char QUOT_MARK_CHAR           = '"';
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

enum class TokenType {
    TEXT,

    // template directives
    BLOCK_OPEN, BLOCK_CLOSE,
    EXPR_OPEN, EXPR_CLOSE,
    TMPL_COMMENT_OPEN, TMPL_COMMENT_CLOSE,
    TRIM_BLOCK_OPEN, TRIM_BLOCK_CLOSE,
    TRIM_EXPR_OPEN, TRIM_EXPR_CLOSE,
    TRIM_TMPL_COMMENT_OPEN, TRIM_TMPL_COMMENT_CLOSE,

    IDENTIFIER,

    ASSIGNMENT_OP,

    // arithmetical operators
    SUM_OP, MULT_OP, SUBT_OP, DIV_OP, INT_DIV_OP, MODULO_OP,

    LENGTH_OP,

    // elementary bool operators
    EQ_OP, NEQ_OP, LT_OP, GT_OP, LEQ_OP, GEQ_OP, MATCH_OP,

    // compound bool operators
    NOT_OP, AND_OP, OR_OP,

    // literals
    INT_LIT, FLOAT_LIT, STRING_LIT, BOOL_LIT,

    // control keywords
    IF, ELSE, FOR, IN, END,

    NIL,

    // parentheses
    PARENTH_OPEN, PARENTH_CLOSE,
    BRACKET_OPEN, BRACKET_CLOSE,
    BRACE_OPEN, BRACE_CLOSE, 

    COMMA_DELIM, COLON_DELIM,

    COMMENT_LINE,

    // "invalid" default value
    UNDEFINED
};

#endif // !_TEXTTEMPLATOR_TOKEN_TYPE_H_
