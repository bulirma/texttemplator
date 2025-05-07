#include "texttemplator/variable/AssocArrVariable.h"

#include "texttemplator/Util.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/variable/Variable.h"


AssocArrVariable::AssocArrVariable():
    Variable(""), m_vars() {}

AssocArrVariable::AssocArrVariable(const std::string& fullname):
    Variable(fullname), m_vars() {}

AssocArrVariable::AssocArrVariable(const std::string& name, const std::string& fullname):
    Variable(name, fullname), m_vars() {}

memory_t* AssocArrVariable::get_assoc(const std::vector<std::string>& path) {
    auto vars = &m_vars;
    std::string name;
    for (std::size_t i = 0; i < path.size() - 1; ++i) {
        name += path[i];
        auto it = vars->find(path[i]);
        if (it == vars->end()) {
            auto arr = std::make_unique<AssocArrVariable>(path[i], name);
            vars->emplace(std::make_pair(path[i], std::move(arr)));
            continue;
        }
        AssocArrVariable* arr = dynamic_cast<AssocArrVariable*>((*vars)[path[i]].get());
        vars = &arr->m_vars;
    }
    return vars;
}

bool AssocArrVariable::exists(const std::string& name) {
    auto vars = &m_vars;
    auto parts = split(name, DOT_CHAR);
    const std::string& varname = parts[parts.size() - 1];
    for (std::size_t i = 0; i < parts.size() - 1; ++i) {
        auto it = vars->find(parts[i]);
        if (it == vars->end()) {
            return false;
        }
        AssocArrVariable* arr = dynamic_cast<AssocArrVariable*>((*vars)[parts[i]].get());
        vars = &arr->m_vars;
    }
    auto it = vars->find(varname);
    return it == vars->end();
}

Variable* AssocArrVariable::get_var(const std::string& name) {
    auto parts = split(name, DOT_CHAR);
    const std::string& varname = parts[parts.size() - 1];
    auto vars = get_assoc(parts);
    auto it = vars->find(varname);
    if (it == vars->end()) {
        std::string fullname = m_fullname.empty() ? name : m_fullname + DOT_CHAR + name;
        auto nil = std::make_unique<NilVariable>(varname, fullname);
        vars->emplace(std::make_pair(varname, std::move(nil)));
        it = vars->find(varname);
    }
    return it->second.get();
}

void AssocArrVariable::set_var(const std::string& fullname, std::unique_ptr<Variable>&& value) {
    auto parts = split(fullname, DOT_CHAR);
    const std::string& varname = parts[parts.size() - 1];
    auto vars = get_assoc(parts);
    auto it = vars->find(varname);
    if (it == vars->end()) {
        vars->emplace(std::make_pair(varname, std::move(value)));
        return;
    }
    (*vars)[varname] = std::move(value);
}
