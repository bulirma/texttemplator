#ifndef _TEXTTEMPLATOR_VARIABLE_H_
#define _TEXTTEMPLATOR_VARIABLE_H_


#include <array>
#include <string_view>

#include "texttemplator/Alias.h"


enum class VarType { UNDEFINED, INT, FLOAT, BOOL, STRING, ASSOC_ARR, NIL };

constexpr std::array<std::string_view, static_cast<std::size_t>(VarType::NIL) + 1> VarTypeRepr = {
    "U", "I", "F", "B", "S", "A", "N"
};

class Variable {
protected:
    ts_t m_id;

public:
    Variable(ts_t id): m_id(id) {}

    virtual ~Variable() {}

    inline ts_t id() const {
        return m_id;
    }

    virtual VarType type() const = 0;
};


#endif // !_TEXTTEMPLATOR_VARIABLE_H_
