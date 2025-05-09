#ifndef _TEXTTEMPLATOR_BOOL_VARIABLE_H_
#define _TEXTTEMPLATOR_BOOL_VARIABLE_H_


#include "texttemplator/variable/Variable.h"


class BoolVariable: public Variable {
private:
    bool m_value;

public:
    BoolVariable(ts_t id): Variable(id) {}
    BoolVariable(ts_t id, bool value): Variable(id), m_value(value) {}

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
