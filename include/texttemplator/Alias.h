#ifndef _TEXTTEMPLAT0R_ALIAS_H_
#define _TEXTTEMPLAT0R_ALIAS_H_


#include <cmath>
#include <concepts>
#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>


class Token;
class Node;

using ts_t = std::size_t;
using i64_t = std::int64_t;
using dbl_t = std::double_t;
using str_t = std::string;

using token_list_t = std::vector<std::unique_ptr<Token>>;
using node_list_t = std::vector<std::unique_ptr<Node>>;

template<typename T>
concept var_typename = std::same_as<T, i64_t> ||
                       std::same_as<T, dbl_t> ||
                       std::same_as<T, str_t> ||
                       std::same_as<T, bool>;

template<var_typename T, typename enable = void>
class Variable;
class NilVariable;
class AssocArrVariable;

using var_t = std::variant<NilVariable, Variable<i64_t>, Variable<dbl_t>, Variable<str_t>, Variable<bool>, AssocArrVariable>;


#endif // _TEXTTEMPLATER_ALIAS_H_
