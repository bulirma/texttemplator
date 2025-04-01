#ifndef _TEXTTEMPLATOR_PRIMITIVE_VARIABLE_H_
#define _TEXTTEMPLATOR_PRIMITIVE_VARIABLE_H_


#include <concepts>
#include <string>

#include "texttemplator/Type.h"

class NilVariable {
public:
    inline VarType type() const {
        return VarType::NIL;
    }
};

template<var_typename T>
class Variable {
private:
    const std::string m_name;
    T m_value;

public:
    Variable(const std::string name): m_name(name) {}
    Variable(const std::string name, T value): m_name(name), m_value(value) {}

    inline const std::string& name() const {
        return m_name;
    }

    inline void value(T value) {
        m_value = value;
    }

    inline T value() const {
        return m_value;
    }

    inline consteval VarType type() const {
        if (std::same_as<T, i64_t>) {
            return VarType::INT;
        }
        if (std::same_as<T, dbl_t>) {
            return VarType::FLOAT;
        } 
        return VarType::BOOL;
    }
};


#endif // !_TEXTTEMPLATOR_PRIMITIVE_VARIABLE_H_
