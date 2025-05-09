#ifndef _TEXTTEMPLATOR_ASSOC_ARR_VARIABLE_H_
#define _TEXTTEMPLATOR_ASSOC_ARR_VARIABLE_H_


#include "texttemplator/variable/MemoryPath.h"
#include "texttemplator/variable/Variable.h"


class AssocArrVariable: public Variable {
    friend Memory;
private:
    Memory* m_memory_ptr;
    MemoryPathAssocNode* m_memory_node;

public:
    AssocArrVariable(Memory* memory_ptr, MemoryPathAssocNode* node, ts_t id);
    
    ts_t get_var_id(const str_t& varname);

    inline VarType type() const {
        return VarType::ASSOC_ARR;
    }
};


#endif // !_TEXTTEMPLATOR_ASSOC_ARR_VARIABLE_H_
