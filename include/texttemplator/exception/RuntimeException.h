#ifndef _TEXTTEMPLATOR_RUNTIME_EXCEPTION_H_
#define _TEXTTEMPLATOR_RUNTIME_EXCEPTION_H_


#include "texttemplator/exception/Exception.h"
#include "texttemplator/exception/Message.h"


class RuntimeException: public Exception {
private:
    RuntimeException(const std::string& error, const std::string& message) {
        std::ostringstream oss;
        fill_name(oss, RUNTIME_EXCEPTION, error);
        fill_content(oss, message);
        m_message = oss.str();
    }

    RuntimeException(const std::string& error, const Position& position, const std::string& message) {
        handle_position_exception(RUNTIME_EXCEPTION, error, message, position, false);
    }

public:

    inline static RuntimeException type_error_var_expected_as_assignment_indexed_target(const Position& position) {
        return RuntimeException(TYPE_ERROR, position, VAR_EXPECTED_AS_ASSIGN_IDX_TARGET_MSG);
    }

    inline static RuntimeException type_error_indexed_var_must_be_assoc_array(const Position& position) {
        return RuntimeException(TYPE_ERROR, position, IDX_VAR_MUST_BE_ASSOC_MSG);
    }
    
    inline static RuntimeException type_error_invalid_expression(const Position& position) {
        return RuntimeException(TYPE_ERROR, position, INVALID_EXPRESSION_MSG);
    }
    
    inline static RuntimeException type_error_undefined_type(const Position& position) {
        return RuntimeException(TYPE_ERROR, position, UNDEFINED_TYPE_MSG);
    }

    inline static RuntimeException type_error_value_not_available(const Position& position) {
        return RuntimeException(TYPE_ERROR, position, VALUE_NOT_AVAILABLE_MSG);
    }

    inline static RuntimeException type_error_not_stringifiable(const Position& position) {
        return RuntimeException(TYPE_ERROR, position, NOT_STRFIABLE_MSG);
    }

    inline static RuntimeException value_error_zero_division(const Position& position) {
        return RuntimeException(VALUE_ERROR, position, NOT_STRFIABLE_MSG);
    }
};


#endif // !_TEXTTEMPLATOR_RUNTIME_EXCEPTION_H_
