#ifndef _TEXTTEMPLATOR_MESSAGE_H_
#define _TEXTTEMPLATOR_MESSAGE_H_


constexpr char PARSE_EXCEPTION[]                = "Parse exception";
constexpr char MEMORY_EXCEPTION[]               = "Memory exception";
constexpr char TOKENZATION_ERROR[]              = "Tokenization error";
constexpr char EXPRESSION_PARSING_ERROR[]       = "Expression parsing error";
constexpr char ALLOCATION_ERROR[]               = "Allocation error";
constexpr char AT[]                             = "at";
constexpr char SPACE[]                          = " ";
constexpr char PIPE[]                           = "|";
constexpr char SEMICOLON[]                      = ";";
constexpr char PARENTH_OPEN[]                   = "(";
constexpr char PARENTH_CLOSE[]                  = ")";
constexpr char BRACKET_OPEN[]                   = "[";
constexpr char BRACKET_CLOSE[]                  = "]";

constexpr char UNDEFINED_TOKEN_MSG[]            = "Detected undefined token";
constexpr char MISSING_OPERAND_MSG[]            = "Missing operand";
constexpr char INVALID_LEN_OPERAND_MSG[]        = "Invalid length operand";
constexpr char INVALID_EXPR_TOKEN_MSG[]         = "Invalid expression token";
constexpr char UNMATCHED_OPEN_PARENTH_MSG[]     = "Unmatched opening parenthesis";
constexpr char MISSING_CLOSING_BRACKET_MSG[]    = "Missing closing bracket";
constexpr char MISSING_SUBSCRIPT_OPERAND_MSG[]  = "Missing subscript operand";
constexpr char UNUSED_OPERANDS_MSG[]            = "Unused operands";
constexpr char NOT_ENOUGH_MEMORY_MSG[]          = "Not enough memory error";


#endif // !_TEXTTEMPLATOR_MESSAGE_H_
