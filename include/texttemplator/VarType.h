#ifndef _TEXTTEMPLATOR_VAR_TYPE_H_
#define _TEXTTEMPLATOR_VAR_TYPE_H_


#include <cmath>

#include "texttemplator/Alias.h"
#include "texttemplator/Type.h"
#include "texttemplator/ast/PrimitiveVariable.h"

class AssocArrVariable;
class StrVariable;

using var_t = std::variant<NilVariable, Variable<i64_t>, Variable<dbl_t>, Variable<bool>, StrVariable, AssocArrVariable>;

template<typename T>
concept var_t_typename = std::same_as<T, var_t>;


#endif // !_TEXTTEMPLATOR_VAR_TYPE_H_
