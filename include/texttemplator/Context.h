#ifndef _TEXTTEMPLATOR_CONTEXT_H_
#define _TEXTTEMPLATOR_CONTEXT_H_


#include <optional>
#include <string>
#include <vector>

#include "texttemplator/Alias.h"
#include "texttemplator/variable/AssocArrVariable.h"


class Context {
private:
    AssocArrVariable m_memory;
    std::vector<str_t> m_strs;

public:
    Context();

    std::optional<bool> get_bool(std::string name);
    void set_bool(const std::string& name, bool value);

    std::optional<i64_t> get_int(std::string name);
    void set_int(const std::string& name, i64_t value);

    std::optional<dbl_t> get_float(std::string name);
    void set_float(const std::string& name, dbl_t value);

    std::optional<std::string> get_str(std::string name);
    void set_str(const std::string& name, const std::string& value);
};


#endif // !_TEXTTEMPLATOR_CONTEXT_h_
