#ifndef _TEXTTEMPLATOR_VARIABLE_H_
#define _TEXTTEMPLATOR_VARIABLE_H_


#include <string>


enum class VarType { UNDEFINED, INT, FLOAT, BOOL, STRING, ASSOC_ARR, NIL };

class Variable {
protected:
    const std::string m_fullname;

public:
    Variable(const std::string& fullname): m_fullname(fullname) {}

    virtual ~Variable() {}

    inline const std::string& fullname() const {
        return m_fullname;
    }

    virtual VarType type() const = 0;
};

class NilVariable: public Variable {
    using Variable::Variable;

public:
    NilVariable(const std::string& name): Variable(name) {}

    //using Variable::fullname;

    VarType type() const override {
        return VarType::NIL;
    }
};


#endif // !_TEXTTEMPLATOR_VARIABLE_H_
