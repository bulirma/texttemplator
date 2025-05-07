#ifndef _TEXTTEMPLATOR_STR_VARIABLE_H_
#define _TEXTTEMPLATOR_STR_VARIABLE_H_


#include <string>

#include "texttemplator/Alias.h"
#include "texttemplator/variable/Variable.h"


class StrVariable: public Variable {
    using Variable::Variable;

private:
    str_t m_value;

public:
    StrVariable(const std::string& fullname, const str_t& value):
        Variable(fullname), m_value(value) {}

    StrVariable(const std::string& name, const std::string& fullname, const str_t& value):
        Variable(name, fullname), m_value(value) {}

    //using Variable::fullname;

    inline void value(const str_t& value) {
        m_value = value;
    }

    inline str_t value() {
        return m_value;
    }

    VarType type() const override {
        return VarType::STRING;
    }
};


#endif // !_TEXTTEMPLATOR_STR_VARIABLE_H_
