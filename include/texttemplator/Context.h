#ifndef _TEXTTEMPLATOR_CONTEXT_H_
#define _TEXTTEMPLATOR_CONTEXT_H_


#include <optional>
#include <string>
#include <unordered_map>
#include <utility>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/Variable.h"


class Context {
private:
    AssocArrVariable m_memory;

public:
    Context();
    
    template<var_typename T>
    void set_var(const std::string& name, T value) {
        Variable<T> var(name, value);
        //m_memory.emplace(std::make_pair(var.name(), std::move(var)));
    }

    template<var_typename T>
    std::optional<T> get_var(std::string name) {
        //auto it = m_memory.find(name);
        //if (it == m_memory.end()) {
        //    return std::nullopt;
        //}
        //if (typeid(it->second) != typeid(T)) {
        //    // TODO: exception
        //    throw "exception";
        //}
        //return it->second;
    }
};


#endif // !_TEXTTEMPLATOR_CONTEXT_h_
