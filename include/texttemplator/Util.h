#ifndef _TEXTTEMPLATOR_UTIL_H_
#define _TEXTTEMPLATOR_UTIL_H_

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>


bool substr_eq(const std::string& substr, const std::string& text, std::size_t begin, std::size_t end);

std::vector<std::string> split(const std::string& text, char delim = ' ');

std::string multiply_string(const std::string& text, std::int64_t n);

std::double_t float_mod(std::double_t dividend, std::double_t divisor);

std::string str_full_replace(const std::string& text, const std::string& substring, const std::string& replacement);

#endif // !_TEXTTEMPLATOR_UTIL_H_
