#ifndef _TEXTTEMPLATOR_COMPLEX_VARIABLE_H_
#define _TEXTTEMPLATOR_COMPLEX_VARIABLE_H_


#include <concepts>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

#include "texttemplator/Type.h"
#include "texttemplator/Util.h"
#include "texttemplator/VarType.h"
#include "texttemplator/lexer/TokenTextRepr.h"


class StrVariable {
private:
    const std::string m_name;
    std::vector<str_t>& m_memory;
    str_ptr m_pointer;

public:
    StrVariable(const std::string name, str_ptr pointer, std::vector<std::string>& string_memory): 
        m_name(name), m_memory(string_memory), m_pointer(pointer) {}

    inline const std::string& name() const {
        return m_name;
    }

    inline void value(str_ptr pointer) {
        if (pointer >= m_memory.size()) {
            throw "pointer outside of allocated string memory";
        }
        m_pointer = pointer;
    }

    inline const std::string& value() const {
        return m_memory[m_pointer];
    }

    inline VarType type() const {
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

    template<var_t_typename T>
    const T& get_var(const std::string& name) const {
        auto parts = split(name, DOT_CHAR);
        std::unordered_map<std::string, var_t> vars = m_vars;
        for (std::size_t i = 0; i < parts.size() - 1; ++i) {
            auto it = m_vars.find(name);
            if (it == m_vars.end()) {
                vars.insert(std::make_pair(parts[i], NilVariable()));
                return vars[parts[i]];
            }
            //if (std::get<NilVariable>(it->second) == VarType::NIL) {
            //}
            if (typeid(it->second) != typeid(T)) {
                // TODO: exception
                throw "exception";
            }
        }
    }

    template<var_t_typename T>
    T& get_var(const std::string& name) {
    }

    inline VarType type() const {
        return VarType::ASSOC_ARR;
    }
};



#endif // !_TEXTTEMPLATOR_COMPLEX_VARIABLE_H_
