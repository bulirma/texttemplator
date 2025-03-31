#ifndef _TEXTTEMPLATOR_VARIABLE_H_
#define _TEXTTEMPLATOR_VARIABLE_H_


#include <concepts>
#include <string>
#include <type_traits>
#include <unordered_map>

#include "texttemplator/Alias.h"


enum class VarType { INT, FLOAT, BOOL, STRING, ASSOC_ARR, NIL };

class NilVariable {
public:
    inline VarType type() const {
        return VarType::NIL;
    }
};

template<var_typename T>
class Variable<T> {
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

    consteval VarType type() const {
        if (std::same_as<T, i64_t>) {
            return VarType::INT;
        }
        if (std::same_as<T, dbl_t>) {
            return VarType::FLOAT;
        } 
        if (std::same_as<T, bool>) {
            return VarType::BOOL;
        }
        return VarType::STRING;
    }
};

class AssocArrVariable {
private:
    const std::string m_name;
    std::unordered_map<std::string, var_t> m_vars;

public:
    AssocArrVariable(const std::string name): m_name(name), m_vars() {}

    inline const std::string& name() const {
        return m_name;
    }

    inline VarType type() const {
        return VarType::ASSOC_ARR;
    }
};


#endif // !_TEXTTEMPLATOR_VARIABLE_H_
