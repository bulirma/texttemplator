#ifndef _TEXTTEMPLATOR_PARSE_EXCEPTION_H_
#define _TEXTTEMPLATOR_PARSE_EXCEPTION_H_


#include <sstream>

#include "texttemplator/Position.h"
#include "texttemplator/exception/Exception.h"
#include "texttemplator/exception/Message.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/TokenTextRepr.h"


class ParseException: public Exception {
private:
    ParseException(const std::string& error, const TextPosition& position, const std::string& message) {
        std::ostringstream oss;
        oss << error << SPACE << AT;
        oss << position.m_index << SPACE;
        oss << PARENTH_OPEN << position.m_line << COLON_CHAR << position.m_column << PARENTH_CLOSE;
        oss << COLON_CHAR << SPACE << message;
        m_message = oss.str();
    }

public:
    static ParseException tokenization_error_undefined_token(const TextPosition& position) {
        return ParseException(TOKENZATION_ERROR, position, UNDEFINED_TOKEN_MSG);
    }
};


#endif // !_TEXTTEMPLATOR_PARSE_EXCEPTION_H_
