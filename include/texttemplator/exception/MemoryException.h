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

public:
    inline static MemoryException allocation_error_not_enough_memory(const TextPosition& position,
                                                                     const std::string& info) {
        return MemoryException(ALLOCATION_ERROR, position, NOT_ENOUGH_MEMORY_MSG, info, true);
    }

    inline static MemoryException allocation_error_not_enough_memory(const Position& position,
                                                                     const std::string& info) {
        return MemoryException(ALLOCATION_ERROR, position, NOT_ENOUGH_MEMORY_MSG, info, false);
    }
};


#endif // !_TEXTTEMPLATOR_MEMORY_EXCEPTION_H_
