#ifndef _TEXTTEMPLATOR_MESSAGE_H_
#define _TEXTTEMPLATOR_MESSAGE_H_


constexpr char RUNTIME_EXCEPTION[]                      = "Runtime exception";
constexpr char PARSE_EXCEPTION[]                        = "Parse exception";
constexpr char MEMORY_EXCEPTION[]                       = "Memory exception";
constexpr char TOKENZATION_ERROR[]                      = "Tokenization error";
constexpr char EXPRESSION_PARSING_ERROR[]               = "Expression parsing error";
constexpr char PARSING_ERROR[]                          = "Parsing error";
constexpr char ALLOCATION_ERROR[]                       = "Allocation error";
constexpr char TYPE_ERROR[]                             = "Type error";
constexpr char VALUE_ERROR[]                            = "Value error";
constexpr char ACCESS_ERROR[]                           = "Access error";
constexpr char AT[]                                     = "at";
constexpr char NEWLINE_TEXT_REPR[]                      = "\\n";
constexpr char AT_SYMBOL[]                              = "@";
constexpr char TICK[]                                   = "`";
constexpr char SPACE[]                                  = " ";
constexpr char PIPE[]                                   = "|";
constexpr char SEMICOLON[]                              = ";";
constexpr char PARENTH_OPEN[]                           = "(";
constexpr char PARENTH_CLOSE[]                          = ")";
constexpr char BRACKET_OPEN[]                           = "[";
constexpr char BRACKET_CLOSE[]                          = "]";

constexpr char VARIABLE[]                               = "variable";
constexpr char VARIABLE_ID[]                            = "variable id";

constexpr char UNDEFINED_TOKEN_MSG[]                    = "Detected undefined token";
constexpr char SYNTAX_ERROR_MSG[]                       = "Syntax error";
constexpr char MISSING_OPERAND_MSG[]                    = "Missing operand";
constexpr char INVALID_LEN_OPERAND_MSG[]                = "Invalid length operand";
constexpr char INVALID_EXPR_TOKEN_MSG[]                 = "Invalid expression token";
constexpr char UNMATCHED_OPEN_PARENTH_MSG[]             = "Unmatched open parenthesis";
constexpr char MISSING_CLOSING_BRACKET_MSG[]            = "Missing closing bracket";
constexpr char MISSING_SUBSCRIPT_OPERAND_MSG[]          = "Missing subscript operand";
constexpr char MISSING_IF_STATEMENT_MSG[]               = "Missing if statement for else branch";
constexpr char UNUSED_OPERANDS_MSG[]                    = "Unused operands";
constexpr char UNMATCHED_OPEN_BRACE_MSG[]               = "Unmatched opening brace";
constexpr char MISSING_HEADER_OPENING_PARETH_MSG[]      = "Missing header opening parenthesis";
constexpr char EARLY_CONTROL_BLOCK_CLOSING_MSG[]        = "Early control block closing";
constexpr char UNEXPECTED_END_MSG[]                     = "Unexpected end";
constexpr char NIL_NOT_ACCEPTED_BY_OPERATOR_MSG[]       = "Operator does not accpet nil";
constexpr char LEFT_OPERAND_UNASSIGNABLE_MSG[]          = "Cannot assign to left operand of given type";
constexpr char INVALID_TOKEN_MSG[]                      = "Invalid token";
constexpr char VAR_EXPECTED_AS_ASSIGN_IDX_TARGET_MSG[]  = "Indexed token of assignment target must be a variable";
constexpr char IDX_VAR_MUST_BE_ASSOC_MSG[]              = "Indexed varible must be associative array";
constexpr char INVALID_EXPRESSION_MSG[]                 = "Expression is not valid (bad operation)";
constexpr char UNDEFINED_TYPE_MSG[]                     = "Undefined type (inferation failed)";
constexpr char CONDITION_EXPRESSION_REQUIRED[]          = "Condition expression required";
constexpr char VALUE_NOT_AVAILABLE_MSG[]                = "Value not available";
constexpr char NOT_STRFIABLE_MSG[]                      = "Given type is not stringifiable";
constexpr char ZERO_DIVISION_MSG[]                      = "Division by zero";
constexpr char NOT_ENOUGH_MEMORY_MSG[]                  = "Not enough memory error";
constexpr char VARIABLE_IS_NOT_ASSOC_MSG[]              = "The variable is not an associative array";
constexpr char VARIABLE_ID_NOT_FOUND_MSG[]              = "There is no variable with given id";


#endif // !_TEXTTEMPLATOR_MESSAGE_H_
