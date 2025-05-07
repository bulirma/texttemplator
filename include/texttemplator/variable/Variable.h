#ifndef _TEXTTEMPLATOR_VARIABLE_H_
#define _TEXTTEMPLATOR_VARIABLE_H_


#include <string>

#include "texttemplator/Util.h"
#include "texttemplator/lexer/TokenTextRepr.h"


enum class VarType { UNDEFINED, INT, FLOAT, BOOL, STRING, ASSOC_ARR, NIL };

constexpr std::array<std::string_view, static_cast<std::size_t>(VarType::NIL) + 1> VarTypeRepr = {
    "U", "I", "F", "B", "S", "A", "N"
};

class Variable {
protected:
    std::string m_name;
    std::string m_fullname;

public:
    Variable(const std::string& fullname): m_fullname(fullname) {
        if (fullname.empty()) {
            m_name = "";
            return;
        }
        auto parts = split(fullname, DOT_CHAR);
        m_name = parts[parts.size() - 1];
    }

    Variable(const std::string& name, const std::string& fullname): m_name(name), m_fullname(fullname) {}

    virtual ~Variable() {}

    inline std::string name() const {
        return m_name;
    }
    inline std::string fullname() const {
        return m_fullname;
    }

    virtual VarType type() const = 0;
};

class NilVariable: public Variable {
    using Variable::Variable;

public:
    NilVariable(const std::string& fullname): Variable(fullname) {}
    NilVariable(const std::string& name, const std::string& fullname): Variable(name, fullname) {}

    //using Variable::fullname;

    VarType type() const override {
        return VarType::NIL;
    }
};


#endif // !_TEXTTEMPLATOR_VARIABLE_H_
