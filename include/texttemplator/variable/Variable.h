#ifndef _TEXTTEMPLATOR_VARIABLE_H_
#define _TEXTTEMPLATOR_VARIABLE_H_


#include <string>


enum class VarType { UNDEFINED, INT, FLOAT, BOOL, STRING, ASSOC_ARR, NIL };

class Variable {
protected:
    const std::string m_name;

public:
    Variable(const std::string& name): m_name(name) {}

    virtual ~Variable() {}

    inline const std::string& name() const {
        return m_name;
    }

    virtual VarType type() const = 0;
};

class NilVariable: public Variable {
    using Variable::Variable;

public:
    NilVariable(const std::string& name): Variable(name) {}

    using Variable::name;

    VarType type() const override {
        return VarType::NIL;
    }
};


#endif // !_TEXTTEMPLATOR_VARIABLE_H_
