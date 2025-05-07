#ifndef _TEXTTEMPLATOR_FLOAT_VARIABLE_H_
#define _TEXTTEMPLATOR_FLOAT_VARIABLE_H_


#include <string>

#include "texttemplator/Alias.h"
#include "texttemplator/variable/Variable.h"


class FloatVariable: public Variable {
    using Variable::Variable;
    
private:
    dbl_t m_value;

public:
    FloatVariable(const std::string& fullname, dbl_t value):
        Variable(fullname), m_value(value) {}

    FloatVariable(const std::string& name, const std::string& fullname, dbl_t value):
        Variable(name, fullname), m_value(value) {}

    //using Variable::fullname;

    inline void value(dbl_t value) {
        m_value = value;
    }

    inline dbl_t value() {
        return m_value;
    }

    VarType type() const override {
        return VarType::FLOAT;
    }
};


#endif // !_TEXTTEMPLATOR_FLOAT_VARIABLE_H_
