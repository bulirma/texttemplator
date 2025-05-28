#ifndef _TEXTTEMPLATOR_TOKEN_TYPE_H_
#define _TEXTTEMPLATOR_TOKEN_TYPE_H_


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
    NEWLINE,

    ASSIGNMENT_OP,

    // arithmetical operators
    SUM_OP, MULT_OP, SUBT_OP, DIV_OP,
    INT_DIV_OP, MODULO_OP,

    LENGTH_OP,

    // elementary bool operators
    EQ_OP, NEQ_OP,
    LT_OP, GT_OP, LEQ_OP, GEQ_OP,
    MATCH_OP, NOT_MATCH_OP,

    // compound bool operators
    NOT_OP, AND_OP, OR_OP,

    // literals
    INT_LIT, FLOAT_LIT, STRING_LIT, BOOL_LIT,
    FLOAT_NAN, FLOAT_INF,

    // control keywords
    IF, ELSE, FOR, BREAK, CONTINUE, END,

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
