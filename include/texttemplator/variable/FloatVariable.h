#ifndef _TEXTTEMPLATOR_FLOAT_VARIABLE_H_
#define _TEXTTEMPLATOR_FLOAT_VARIABLE_H_


#include "texttemplator/Alias.h"
#include "texttemplator/variable/Variable.h"


class FloatVariable: public Variable {
private:
    dbl_t m_value;

public:
    FloatVariable(ts_t id): Variable(id) {}
    FloatVariable(ts_t id, dbl_t value): Variable(id), m_value(value) {}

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
