#ifndef _TEXTTEMPLATOR_EXCEPTION_H_
#define _TEXTTEMPLATOR_EXCEPTION_H_


#include <string>


class Exception {
protected:
    std::string m_message;

    Exception(): m_message() {}

public:
    virtual ~Exception() {}

    Exception(const std::string&& message): m_message(message) {}
    Exception(std::string&& message): m_message(message) {}

    virtual const std::string& what() const {
        return m_message;
    }
};


#endif // !_TEXTTEMPLATOR_EXCEPTION_H_
