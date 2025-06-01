#ifndef _TEXTTEMPLATOR_PARSE_EXCEPTION_H_
#define _TEXTTEMPLATOR_PARSE_EXCEPTION_H_


#include "texttemplator/Position.h"
#include "texttemplator/exception/Exception.h"
#include "texttemplator/exception/Message.h"
#include "texttemplator/lexer/Common.h"


class ParseException: public Exception {
private:
    ParseException(const std::string& error, const std::string& message) {
        std::ostringstream oss;
        fill_name(oss, PARSE_EXCEPTION, error);
        fill_content(oss, message);
        m_message = oss.str();
    }

    ParseException(const std::string& error, const TextPosition& position, const std::string& message) {
        handle_position_exception(PARSE_EXCEPTION, error, message, position, true);
    }

    ParseException(const std::string& error, const Position& position, const std::string& message) {
        handle_position_exception(PARSE_EXCEPTION, error, message, position, false);
    }

public:
    inline static ParseException tokenization_error_undefined_token(const TextPosition& position) {
        return ParseException(TOKENZATION_ERROR, position, UNDEFINED_TOKEN_MSG);
    }

    inline static ParseException expression_parsing_error_missing_operand(const Position& position) {
        return ParseException(EXPRESSION_PARSING_ERROR, position, MISSING_OPERAND_MSG);
    }

    inline static ParseException expression_parsing_error_invalid_length_operand(const Position& position) {
        return ParseException(EXPRESSION_PARSING_ERROR, position, INVALID_LEN_OPERAND_MSG);
    }

    inline static ParseException expression_parsing_error_invalid_expression_token(const Position& position) {
        return ParseException(EXPRESSION_PARSING_ERROR, position, INVALID_EXPR_TOKEN_MSG);
    }

    inline static ParseException expression_parsing_error_unmatched_opening_parethesis(const Position& position) {
        return ParseException(EXPRESSION_PARSING_ERROR, position, UNMATCHED_OPEN_PARENTH_MSG);
    }

    inline static ParseException expression_parsing_error_unused_operands(const Position& position) {
        return ParseException(EXPRESSION_PARSING_ERROR, position, UNUSED_OPERANDS_MSG);
    }

    inline static ParseException expression_parsing_error_missing_closing_bracket(const Position& position) {
        return ParseException(EXPRESSION_PARSING_ERROR, position, MISSING_CLOSING_BRACKET_MSG);
    }

    inline static ParseException expression_parsing_error_missing_subscript_operand(const Position& position) {
        return ParseException(EXPRESSION_PARSING_ERROR, position, MISSING_SUBSCRIPT_OPERAND_MSG);
    }

    inline static ParseException parsing_error_unmatched_opening_brace(const Position& position) {
        return ParseException(PARSING_ERROR, position, UNMATCHED_OPEN_BRACE_MSG);
    }

    inline static ParseException parsing_error_missing_control_header_opening_parenthesis(const Position& position) {
        return ParseException(PARSING_ERROR, position, MISSING_HEADER_OPENING_PARETH_MSG);
    }

    inline static ParseException parsing_error_early_control_block_closing(const Position& position) {
        return ParseException(PARSING_ERROR, position, EARLY_CONTROL_BLOCK_CLOSING_MSG);
    }

    inline static ParseException parsing_error_syntax_error(const Position& position) {
        return ParseException(PARSING_ERROR, position, SYNTAX_ERROR_MSG);
    }

    inline static ParseException parsing_error_unexpected_end() {
        return ParseException(PARSING_ERROR, UNEXPECTED_END_MSG);
    }

    inline static ParseException parsing_error_operator_does_not_accept_nil(const Position& position) {
        return ParseException(PARSING_ERROR, position, NIL_NOT_ACCEPTED_BY_OPERATOR_MSG);
    }

    inline static ParseException parsing_error_left_operand_unassignable(const Position& position) {
        return ParseException(PARSING_ERROR, position, LEFT_OPERAND_UNASSIGNABLE_MSG);
    }

    inline static ParseException parsing_error_missing_if_statement(const Position& position) {
        return ParseException(PARSING_ERROR, position, MISSING_IF_STATEMENT_MSG);
    }

    inline static ParseException parsing_error_invalid_token(const Position& position) {
        return ParseException(PARSING_ERROR, position, INVALID_TOKEN_MSG);
    }

    inline static ParseException parsing_error_required_condition_expression(const Position& position) {
        return ParseException(PARSING_ERROR, position, CONDITION_EXPRESSION_REQUIRED);
    }
};


#endif // !_TEXTTEMPLATOR_PARSE_EXCEPTION_H_
