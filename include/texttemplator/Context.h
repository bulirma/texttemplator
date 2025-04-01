#ifndef _TEXTTEMPLATOR_CONTEXT_H_
#define _TEXTTEMPLATOR_CONTEXT_H_


#include <iostream>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "texttemplator/Alias.h"
#include "texttemplator/Type.h"
#include "texttemplator/ast/PrimitiveVariable.h"
#include "texttemplator/ast/ComplexVariable.h"


class Context {
private:
    AssocArrVariable m_memory;
    std::vector<str_t> m_strs;

public:
    Context(): m_memory("memory"), m_strs() {}
    
    template<ctx_var_typename T>
    void set_var(const std::string& name, T value) {
        Variable<T> var(name, value);
        //m_memory.emplace(std::make_pair(var.name(), std::move(var)));
    }

    template<ctx_var_typename T>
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
