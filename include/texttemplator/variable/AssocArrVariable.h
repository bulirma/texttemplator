#ifndef _TEXTTEMPLATOR_ASSOC_ARR_VARIABLE_H_
#define _TEXTTEMPLATOR_ASSOC_ARR_VARIABLE_H_


#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "texttemplator/Util.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/variable/Variable.h"


class AssocArrVariable: public Variable {
    using Variable::Variable;
private:
    std::unordered_map<std::string, std::unique_ptr<Variable>> m_vars;

    std::unordered_map<std::string, std::unique_ptr<Variable>>* get_assoc(const std::vector<std::string>& path) {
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

public:
    AssocArrVariable(const std::string& name): Variable(name), m_vars() {}

    using Variable::name;

    Variable* get_var(const std::string& name) {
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

    void set_var(const std::string& name, std::unique_ptr<Variable>&& value) {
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

    inline VarType type() const {
        return VarType::ASSOC_ARR;
    }
};


#endif // !_TEXTTEMPLATOR_ASSOC_ARR_VARIABLE_H_
