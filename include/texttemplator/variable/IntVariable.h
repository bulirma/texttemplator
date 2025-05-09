#ifndef _TEXTTEMPLATOR_INT_VARIABLE_H_
#define _TEXTTEMPLATOR_INT_VARIABLE_H_


#include "texttemplator/Alias.h"
#include "texttemplator/variable/Variable.h"


class IntVariable: public Variable {
private:
    i64_t m_value;

public:
    IntVariable(ts_t id): Variable(id) {}
    IntVariable(ts_t id, i64_t value): Variable(id), m_value(value) {}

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
