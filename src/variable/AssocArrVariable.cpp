#include "texttemplator/variable/AssocArrVariable.h"

#include "texttemplator/Util.h"
#include "texttemplator/lexer/TokenTextRepr.h"


memory_t* AssocArrVariable::get_assoc(const std::vector<std::string>& path) {
    auto vars = &m_vars;
    for (std::size_t i = 0; i < path.size() - 1; ++i) {
        auto it = vars->find(path[i]);
        if (it == vars->end()) {
            auto arr = std::make_unique<AssocArrVariable>(path[i]);
            vars->emplace(std::make_pair(path[i], std::move(arr)));
            continue;
        }
        AssocArrVariable* arr = dynamic_cast<AssocArrVariable*>((*vars)[path[i]].get());
        vars = &arr->m_vars;
    }
    return vars;
}

Variable* AssocArrVariable::get_var(const std::string& name) {
    auto parts = split(name, DOT_CHAR);
    const std::string& varname = parts[parts.size() - 1];
    auto vars = get_assoc(parts);
    auto it = vars->find(varname);
    if (it == vars->end()) {
        auto nil = std::make_unique<AssocArrVariable>(varname);
        vars->emplace(std::make_pair(varname, std::move(nil)));
    }
    return (*vars)[varname].get();
}

void AssocArrVariable::set_var(const std::string& name, std::unique_ptr<Variable>&& value) {
    auto parts = split(name, DOT_CHAR);
    const std::string& varname = parts[parts.size() - 1];
    auto vars = get_assoc(parts);
    auto it = vars->find(varname);
    if (it == vars->end()) {
        vars->emplace(std::make_pair(varname, std::move(value)));
        return;
    }
    (*vars)[varname] = std::move(value);
}
