#ifndef _TEXTTEMPLATOR_CONTEXT_H_
#define _TEXTTEMPLATOR_CONTEXT_H_


#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "texttemplator/Alias.h"
#include "texttemplator/variable/AssocArrVariable.h"
#include "texttemplator/variable/BoolVariable.h"
#include "texttemplator/variable/FloatVariable.h"
#include "texttemplator/variable/IntVariable.h"
#include "texttemplator/variable/StrVariable.h"
#include "texttemplator/variable/Variable.h"


class Context {
private:
    AssocArrVariable m_memory;
    std::vector<str_t> m_strs;

public:
    Context(): m_memory("memory"), m_strs() {}

    std::optional<bool> get_bool(std::string name) {
        Variable* var = m_memory.get_var(name);
        if (var->type() == VarType::BOOL) {
            return dynamic_cast<BoolVariable*>(var)->value();
        }
        return std::nullopt;
    }

    void set_bool(const std::string& name, bool value) {
        m_memory.set_var(name, std::make_unique<BoolVariable>(name, value));
    }

    std::optional<i64_t> get_int(std::string name) {
        Variable* var = m_memory.get_var(name);
        if (var->type() == VarType::INT) {
            return dynamic_cast<IntVariable*>(var)->value();
        }
        return std::nullopt;
    }

    void set_int(const std::string& name, i64_t value) {
        m_memory.set_var(name, std::make_unique<IntVariable>(name, value));
    }

    std::optional<dbl_t> get_float(std::string name) {
        Variable* var = m_memory.get_var(name);
        if (var->type() == VarType::FLOAT) {
            return dynamic_cast<FloatVariable*>(var)->value();
        }
        return std::nullopt;
    }

    void set_float(const std::string& name, dbl_t value) {
        m_memory.set_var(name, std::make_unique<FloatVariable>(name, value));
    }

    std::optional<std::string> get_str(std::string name) {
        Variable* var = m_memory.get_var(name);
        if (var->type() == VarType::FLOAT) {
            std::string value = dynamic_cast<StrVariable*>(var)->value();
            return value;
        }
        return std::nullopt;
    }

    void set_str(const std::string& name, const std::string& value) {
        m_strs.push_back(value);
        m_memory.set_var(name, std::make_unique<StrVariable>(name, m_strs.size() - 1, m_strs));
    }
};


#endif // !_TEXTTEMPLATOR_CONTEXT_h_
