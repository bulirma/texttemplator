#ifndef _TEXTTEMPLAT0R_ALIAS_H_
#define _TEXTTEMPLAT0R_ALIAS_H_


#include <cmath>
#include <cstddef>
#include <memory>
#include <spdlog/logger.h>
#include <string>
#include <vector>


class Token;
class Node;

using ts_t = std::size_t;
using i64_t = std::int64_t;
using dbl_t = std::double_t;
using str_t = std::string;

using str_ptr = ts_t;

using token_list_t = std::vector<std::unique_ptr<Token>>;
using node_list_t = std::vector<std::unique_ptr<Node>>;

using const_token_list_it_t = token_list_t::const_iterator;

using logger_ptr_t = std::shared_ptr<spdlog::logger>;


#endif // _TEXTTEMPLATER_ALIAS_H_
