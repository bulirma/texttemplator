#ifndef _TEXTTEMPLATOR_MEMORY_H_
#define _TEXTTEMPLATOR_MEMORY_H_


#include <memory>
#include <unordered_map>

#include "texttemplator/Alias.h"
#include "texttemplator/variable/MemoryPath.h"
#include "texttemplator/variable/Variable.h"


class Memory {
private:
    std::unordered_map<ts_t, std::unique_ptr<Variable>> m_memory;
    std::unordered_map<ts_t, str_t> m_var_names;
    std::unique_ptr<MemoryPathAssocNode> m_memory_tree_root;
    ts_t m_id_counter;

    ts_t new_var_id(MemoryPathAssocNode* assoc, const str_t& varname);

public:
    Memory();

    ts_t new_assoc_var_id(MemoryPathAssocNode* assoc, const str_t& varname);
    ts_t new_nil_var_id(MemoryPathAssocNode* assoc, const str_t& varname);

    Variable* get_var(ts_t id) const;
    Variable* get_var(const str_t& name);

    void set_var(ts_t id, std::unique_ptr<Variable>&& var);
    void set_var(const str_t& name, std::unique_ptr<Variable>&& var);

    void change_to_assoc_var(ts_t id);
    void assign_assoc_var(ts_t target_id, ts_t source_id);

    void new_int_var(const str_t& name, i64_t value);
    void new_float_var(const str_t& name, dbl_t value);
    void new_bool_var(const str_t& name, bool value);
    void new_str_var(const str_t& name, const str_t& value);

    const str_t& get_var_name(ts_t id) const;

    void print() const {
        m_memory_tree_root->print(0);
    }
};


#endif // !_TEXTTEMPLATOR_MEMORY_H_
