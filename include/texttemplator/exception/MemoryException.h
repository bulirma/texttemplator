#ifndef _TEXTTEMPLATOR_MEMORY_EXCEPTION_H_
#define _TEXTTEMPLATOR_MEMORY_EXCEPTION_H_


#include "texttemplator/exception/Exception.h"
#include "texttemplator/exception/Message.h"


class MemoryException: public Exception {
private:
    MemoryException(const std::string& error, const Position& position, const std::string& message,
                    const std::string& info, bool is_text_position) {
        handle_position_exception(MEMORY_EXCEPTION, error, message, position, is_text_position);
        m_message += std::string(SEMICOLON) + std::string(SPACE) + info;
    }

    MemoryException(const std::string& error, const std::string& message, const std::string& varname) {
        handle_varname_exception(MEMORY_EXCEPTION, error, message, varname);
    }

    MemoryException(const std::string& error, const std::string& message,
                    const std::string& varname, const std::string& info) {
        handle_varname_exception(MEMORY_EXCEPTION, error, message, varname);
        m_message += std::string(SEMICOLON) + std::string(SPACE) + info;
    }

    MemoryException(const std::string& error, const std::string& message, ts_t id) {
        handle_id_exception(MEMORY_EXCEPTION, error, message, id);
    }

public:
    inline static MemoryException allocation_error_not_enough_memory(const TextPosition& position,
                                                                     const std::string& info) {
        return MemoryException(ALLOCATION_ERROR, position, NOT_ENOUGH_MEMORY_MSG, info, true);
    }

    inline static MemoryException allocation_error_not_enough_memory(const Position& position,
                                                                     const std::string& info) {
        return MemoryException(ALLOCATION_ERROR, position, NOT_ENOUGH_MEMORY_MSG, info, false);
    }

    inline static MemoryException allocation_error_not_enough_memory(const std::string& varname,
                                                                     const std::string& info) {
        return MemoryException(ALLOCATION_ERROR, NOT_ENOUGH_MEMORY_MSG, varname, info);
    }

    inline static MemoryException access_error_variable_is_not_assoc(const std::string& varname) {
        return MemoryException(ALLOCATION_ERROR, VARIABLE_IS_NOT_ASSOC_MSG, varname);
    }

    inline static MemoryException access_error_variable_id_not_found(ts_t id) {
        return MemoryException(ALLOCATION_ERROR, VARIABLE_ID_NOT_FOUND_MSG, id);
    }
};


#endif // !_TEXTTEMPLATOR_MEMORY_EXCEPTION_H_
