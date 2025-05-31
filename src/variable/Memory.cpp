#include "texttemplator/variable/Memory.h"

#include <algorithm>
#include <memory>
#include <new>
#include <vector>

#include "texttemplator/exception/MemoryException.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/variable/AssocArrVariable.h"
#include "texttemplator/variable/BoolVariable.h"
#include "texttemplator/variable/FloatVariable.h"
#include "texttemplator/variable/IntVariable.h"
#include "texttemplator/variable/MemoryPath.h"
#include "texttemplator/variable/StrVariable.h"
#include "texttemplator/variable/NilVariable.h"
#include "texttemplator/variable/Variable.h"


Memory::Memory(): m_memory(), m_var_names(), m_id_counter(1) {
    try {
        m_memory_tree_root = std::make_unique<MemoryPathAssocNode>(this, 0);
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory("<special memory root node variable>", e.what());
    }
}

ts_t Memory::new_var_id(MemoryPathAssocNode* assoc, const str_t& varname) {
    ts_t id = m_id_counter++;
    str_t name;
    if (assoc->get_id() == 0) {
        name = varname;
    } else {
        auto assoc_pair = m_var_names.find(assoc->get_id());
        if (assoc_pair == m_var_names.end()) {
            throw MemoryException::access_error_variable_id_not_found(assoc->get_id());
        }
        name = assoc_pair->second + DOT_CHAR + varname;
    }
    m_var_names.emplace(id, name);
    //assoc->m_children.emplace(varname, id);
    return id;
}

ts_t Memory::new_assoc_var_id(MemoryPathAssocNode* assoc, const str_t& varname) {
    ts_t id = new_var_id(assoc, varname);
    auto it = assoc->m_children.find(varname);
    try {
        if (it == assoc->m_children.end()) {
            assoc->m_children.emplace(varname, std::make_unique<MemoryPathAssocNode>(this, id));
        } else {
            assoc->m_children[varname] = std::make_unique<MemoryPathAssocNode>(this, id);
        }
        MemoryPathAssocNode* new_assoc = dynamic_cast<MemoryPathAssocNode*>(assoc->m_children[varname].get());
        m_memory.emplace(id, std::make_unique<AssocArrVariable>(this, new_assoc, id));
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(get_var_name(id), e.what());
    }
    return id;
}

ts_t Memory::new_nil_var_id(MemoryPathAssocNode* assoc, const str_t& varname) {
    ts_t id = new_var_id(assoc, varname);
    try {
        assoc->m_children.emplace(varname, std::make_unique<MemoryPathLeaf>(id));
        m_memory.emplace(id, std::make_unique<NilVariable>(id));
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(get_var_name(id), e.what());
    }
    return id;
}

Variable* Memory::get_var(ts_t id) const {
    auto it = m_memory.find(id);
    if (it == m_memory.end()) {
        throw MemoryException::access_error_variable_id_not_found(id);
    }
    return it->second.get();
}

Variable* Memory::get_var(const str_t& name) {
    std::optional<ts_t> possible_id = m_memory_tree_root->try_get_var_id(name);
    ts_t id;
    if (possible_id.has_value()) {
        id = possible_id.value();
    } else {
        auto it = std::find(name.rbegin(), name.rend(), DOT_CHAR);
        if (it == name.rend()) {
            id = new_nil_var_id(m_memory_tree_root.get(), name);
        } else {
            ts_t pivot = name.size() - 1 - (it - name.rbegin());
            str_t assoc_name = name.substr(0, pivot);
            str_t varname = name.substr(pivot + 1);
            Variable* assoc_var = get_var(assoc_name);
            AssocArrVariable* assoc = dynamic_cast<AssocArrVariable*>(assoc_var);
            id = new_nil_var_id(assoc->m_memory_node, varname);
        }
    }
    return get_var(id);
}

void Memory::set_var(ts_t id, std::unique_ptr<Variable>&& var) {
    auto it = m_memory.find(id);
    if (it == m_memory.end()) {
        throw MemoryException::access_error_variable_id_not_found(id);
    }
    m_memory[id] = std::move(var);
    std::vector<ts_t> deleted_ids;
    m_memory_tree_root->set_var_id(get_var_name(id), id, deleted_ids);
    for (auto deleted_id: deleted_ids) {
        m_var_names.erase(deleted_id);
        m_memory.erase(deleted_id);
    }
}

void Memory::set_var(const str_t& name, std::unique_ptr<Variable>&& var) {
    std::optional<ts_t> possible_id = m_memory_tree_root->try_get_var_id(name);
    ts_t id = possible_id.value_or(m_id_counter++);
    if (possible_id.has_value()) {
        m_var_names[id] = name;
        m_memory[id] = std::move(var);
    } else {
        m_var_names.emplace(id, name);
        m_memory.emplace(id, std::move(var));
    }
    std::vector<ts_t> deleted_ids;
    m_memory_tree_root->set_var_id(name, id, deleted_ids);
    for (auto deleted_id: deleted_ids) {
        m_var_names.erase(deleted_id);
        m_memory.erase(deleted_id);
    }
}

void Memory::change_to_assoc_var(ts_t id) {
    if (get_var(id)->type() == VarType::ASSOC_ARR) {
        return;
    }
    const str_t& name = get_var_name(id);
    auto it = std::find(name.rbegin(), name.rend(), DOT_CHAR);
    MemoryPathAssocNode* assoc_node;
    if (it == name.rend()) {
        assoc_node = m_memory_tree_root.get();
    } else {
        ts_t pivot = name.size() - 1 - (it - name.rbegin());
        str_t assoc_name = name.substr(0, pivot);
        Variable* assoc_var = get_var(assoc_name);
        AssocArrVariable* assoc = dynamic_cast<AssocArrVariable*>(assoc_var);
        assoc_node = assoc->m_memory_node;
    }
    m_memory[id] = std::make_unique<AssocArrVariable>(this, assoc_node, id);
}

void Memory::assign_assoc_var(ts_t target_id, ts_t source_id) {
    Variable* source = get_var(source_id);
    AssocArrVariable* source_assoc = dynamic_cast<AssocArrVariable*>(source);
    set_var(target_id, std::make_unique<AssocArrVariable>(this, source_assoc->m_memory_node, target_id));
}

void Memory::new_int_var(const str_t& name, i64_t value) {
    try {
        set_var(name, std::make_unique<IntVariable>(m_id_counter, value));
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(name, e.what());
    }
}

void Memory::new_float_var(const str_t& name, dbl_t value) {
    try {
        set_var(name, std::make_unique<FloatVariable>(m_id_counter, value));
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(name, e.what());
    }
}

void Memory::new_bool_var(const str_t& name, bool value) {
    try {
        set_var(name, std::make_unique<BoolVariable>(m_id_counter, value));
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(name, e.what());
    }
}

void Memory::new_str_var(const str_t& name, const str_t& value) {
    try {
        set_var(name, std::make_unique<StrVariable>(m_id_counter, value));
    } catch (const std::bad_alloc& e) {
        throw MemoryException::allocation_error_not_enough_memory(name, e.what());
    }
}

const str_t& Memory::get_var_name(ts_t id) const {
    auto it = m_var_names.find(id);
    if (it == m_var_names.end()) {
        throw MemoryException::access_error_variable_id_not_found(id);
    }
    return it->second;
}
