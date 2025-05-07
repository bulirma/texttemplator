#ifndef _TEXTTEMPLATOR_ASSOC_ARR_VARIABLE_H_
#define _TEXTTEMPLATOR_ASSOC_ARR_VARIABLE_H_


#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "texttemplator/variable/Variable.h"


using memory_t = std::unordered_map<std::string, std::unique_ptr<Variable>>;

class AssocArrVariable: public Variable {
    using Variable::Variable;
private:
    memory_t m_vars;

    memory_t* get_assoc(const std::vector<std::string>& path);

public:
    AssocArrVariable();
    AssocArrVariable(const std::string& fullname);
    AssocArrVariable(const std::string& name, const std::string& fullname);

    //using Variable::fullname;
    
    bool exists(const std::string& name);

    Variable* get_var(const std::string& name);
    void set_var(const std::string& name, std::unique_ptr<Variable>&& value);

    inline VarType type() const {
        return VarType::ASSOC_ARR;
    }
};


#endif // !_TEXTTEMPLATOR_ASSOC_ARR_VARIABLE_H_
