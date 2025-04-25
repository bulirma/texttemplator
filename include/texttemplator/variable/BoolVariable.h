#ifndef _TEXTTEMPLATOR_BOOL_VARIABLE_H_
#define _TEXTTEMPLATOR_BOOL_VARIABLE_H_


#include <string>

#include "texttemplator/variable/Variable.h"


class BoolVariable: public Variable {
    using Variable::Variable;

private:
    bool m_value;

public:
    BoolVariable(const std::string& name, bool value): Variable(name), m_value(value) {}

    //using Variable::fullname;

    inline void value(bool value) {
        m_value = value;
    }

    inline bool value() {
        return m_value;
    }

    VarType type() const override {
        return VarType::BOOL;
    }
};


#endif // !_TEXTTEMPLATOR_BOOL_VARIABLE_H_
