#include "texttemplator/variable/AssocArrVariable.h"

#include <optional>

#include "texttemplator/variable/Memory.h"
#include "texttemplator/variable/Variable.h"


AssocArrVariable::AssocArrVariable(Memory* memory_ptr, MemoryPathAssocNode* node, ts_t id):
    Variable(id), m_memory_ptr(memory_ptr), m_memory_node(node) {}


ts_t AssocArrVariable::get_var_id(const str_t& varname) {
    std::optional<ts_t> possible_id = m_memory_node->try_get_var_id(varname);
    if (possible_id.has_value()) {
        return possible_id.value();
    }
    return m_memory_ptr->new_nil_var_id(m_memory_node, varname);
}
