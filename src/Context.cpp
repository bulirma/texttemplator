#include "texttemplator/Context.h"

#include <memory>

#include "texttemplator/variable/BoolVariable.h"
#include "texttemplator/variable/FloatVariable.h"
#include "texttemplator/variable/IntVariable.h"
#include "texttemplator/variable/StrVariable.h"
#include "texttemplator/variable/Variable.h"

Context::Context(): m_memory("memory"), m_strs() {}

std::optional<bool> Context::get_bool(std::string name) {
    Variable* var = m_memory.get_var(name);
    if (var->type() == VarType::BOOL) {
        return dynamic_cast<BoolVariable*>(var)->value();
    }
    return std::nullopt;
}

void Context::set_bool(const std::string& name, bool value) {
    m_memory.set_var(name, std::make_unique<BoolVariable>(name, value));
}

std::optional<i64_t> Context::get_int(std::string name) {
    Variable* var = m_memory.get_var(name);
    if (var->type() == VarType::INT) {
        return dynamic_cast<IntVariable*>(var)->value();
    }
    return std::nullopt;
}

void Context::set_int(const std::string& name, i64_t value) {
    m_memory.set_var(name, std::make_unique<IntVariable>(name, value));
}

std::optional<dbl_t> Context::get_float(std::string name) {
    Variable* var = m_memory.get_var(name);
    if (var->type() == VarType::FLOAT) {
        return dynamic_cast<FloatVariable*>(var)->value();
    }
    return std::nullopt;
}

void Context::set_float(const std::string& name, dbl_t value) {
    m_memory.set_var(name, std::make_unique<FloatVariable>(name, value));
}

std::optional<std::string> Context::get_str(std::string name) {
    Variable* var = m_memory.get_var(name);
    if (var->type() == VarType::FLOAT) {
        std::string value = dynamic_cast<StrVariable*>(var)->value();
        return value;
    }
    return std::nullopt;
}

void Context::set_str(const std::string& name, const std::string& value) {
    m_strs.push_back(value);
    m_memory.set_var(name, std::make_unique<StrVariable>(name, m_strs.size() - 1, m_strs));
}
