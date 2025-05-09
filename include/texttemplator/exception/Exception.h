#ifndef _TEXTTEMPLATOR_EXCEPTION_H_
#define _TEXTTEMPLATOR_EXCEPTION_H_


#include <ostream>
#include <string>

#include "texttemplator/Position.h"
#include "texttemplator/exception/Message.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/TokenTextRepr.h"


class Exception {
protected:
    std::string m_message;

    Exception(): m_message() {}

    static void fill_name(std::ostream& os, const std::string& exception, const std::string& error) {
        os << BRACKET_OPEN << exception << SPACE << PIPE << SPACE << error << BRACKET_CLOSE;
    }

    static void fill_position(std::ostream& os, const Position& position) {
        os << SPACE << PARENTH_OPEN << position.m_line << COLON_CHAR << position.m_column << PARENTH_CLOSE;
    }

    static void fill_content(std::ostream& os, const std::string& message) {
        os << COLON_CHAR << SPACE << message;
    }

    void handle_position_exception(const std::string& exception, const std::string& error, const std::string& message,
                                   const Position& position, bool is_text_position) {
        std::ostringstream oss;
        fill_name(oss, exception, error);
        oss << SPACE << AT;
        if (is_text_position) {
            oss << static_cast<const TextPosition&>(position).m_index << SPACE;
        }
        fill_position(oss, position);
        fill_content(oss, message);
        m_message = oss.str();
    }

    void handle_varname_exception(const std::string& exception, const std::string& error,
                                  const std::string& message, const std::string& varname) {
        std::ostringstream oss;
        fill_name(oss, exception, error);
        fill_content(oss, message);
        oss << SPACE << PARENTH_OPEN << VARIABLE << SPACE << TICK << varname << TICK << PARENTH_CLOSE;
        m_message = oss.str();
    }

    void handle_id_exception(const std::string& exception, const std::string& error,
                             const std::string& message, ts_t id) {
        std::ostringstream oss;
        fill_name(oss, exception, error);
        fill_content(oss, message);
        oss << SPACE << PARENTH_OPEN << VARIABLE_ID << COLON_CHAR << SPACE << id << PARENTH_CLOSE;
        m_message = oss.str();
    }

public:
    virtual ~Exception() {}

    Exception(const std::string&& message): m_message(message) {}
    Exception(std::string&& message): m_message(message) {}

    virtual const std::string& what() const {
        return m_message;
    }
};


#endif // !_TEXTTEMPLATOR_EXCEPTION_H_
