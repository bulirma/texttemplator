#ifndef _TEXTTEMPLATOR_STR_VARIABLE_H_
#define _TEXTTEMPLATOR_STR_VARIABLE_H_


#include "texttemplator/Alias.h"
#include "texttemplator/variable/Variable.h"


class StrVariable: public Variable {
private:
    str_t m_value;

public:
    StrVariable(ts_t id): Variable(id) {}
    StrVariable(ts_t id, const str_t& value): Variable(id), m_value(value) {}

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
