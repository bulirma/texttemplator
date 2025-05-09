#ifndef _TEXTTEMPLATOR_NIL_VARIABLE_H_
#define _TEXTTEMPLATOR_NIL_VARIABLE_H_


#include "texttemplator/variable/Variable.h"


class NilVariable: public Variable {
    using Variable::Variable;

public:
    NilVariable(ts_t id): Variable(id) {}

    VarType type() const override {
        return VarType::NIL;
    }
};


#endif // !_TEXTTEMPLATOR_NIL_VARIABLE_H_
