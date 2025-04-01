#ifndef _TEXTTEMPLATOR_TYPE_H_
#define _TEXTTEMPLATOR_TYPE_H_


#include <cmath>
#include <concepts>
#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

#include "../texttemplator/Alias.h"


enum class VarType { INT, FLOAT, BOOL, STRING, ASSOC_ARR, NIL };

template<typename T>
concept ctx_var_typename = std::same_as<T, i64_t> ||
                           std::same_as<T, dbl_t> ||
                           std::same_as<T, str_t> ||
                           std::same_as<T, bool>;

template<typename T>
concept var_typename = std::same_as<T, i64_t> ||
                       std::same_as<T, dbl_t> ||
                       std::same_as<T, bool>;


#endif // !_TEXTTEMPLATOR_TYPE_H_
