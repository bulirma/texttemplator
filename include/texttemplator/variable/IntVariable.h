#ifndef _TEXTTEMPLATOR_INT_VARIABLE_H_
#define _TEXTTEMPLATOR_INT_VARIABLE_H_


#include <string>

#include "texttemplator/Alias.h"
#include "texttemplator/variable/Variable.h"


class IntVariable: public Variable {
    using Variable::Variable;
    
private:
    i64_t m_value;

public:
    IntVariable(const std::string& fullname, i64_t value):
        Variable(fullname), m_value(value) {}

    IntVariable(const std::string& name, const std::string& fullname, i64_t value):
        Variable(name, fullname), m_value(value) {}

    inline void value(i64_t value) {
        m_value = value;
    }

    inline i64_t value() {
        return m_value;
    }

    VarType type() const override {
        return VarType::INT;
    }
};


#endif // !_TEXTTEMPLATOR_INT_VARIABLE_H_
