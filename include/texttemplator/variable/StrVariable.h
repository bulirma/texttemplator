#ifndef _TEXTTEMPLATOR_STR_VARIABLE_H_
#define _TEXTTEMPLATOR_STR_VARIABLE_H_


#include <string>
#include <vector>

#include "texttemplator/Alias.h"
#include "texttemplator/variable/Variable.h"


class StrVariable: public Variable {
    using Variable::Variable;
private:
    const std::vector<str_t>& m_memory;
    str_ptr m_pointer;

public:
    StrVariable(const std::string& name, str_ptr pointer, const std::vector<str_t>& string_memory): 
        Variable(name), m_memory(string_memory), m_pointer(pointer) {}

    using Variable::name;

    inline void pointer(str_ptr pointer) {
        if (pointer >= m_memory.size()) {
            throw "pointer outside of allocated string memory";
        }
        m_pointer = pointer;
    }

    inline str_ptr pointer() const {
        return m_pointer;
    }

    inline const std::string& value() const {
        return m_memory[m_pointer];
    }

    VarType type() const override {
        return VarType::STRING;
    }
};


#endif // !_TEXTTEMPLATOR_STR_VARIABLE_H_
