#ifndef _TEXTTEMPLATOR_UTIL_H_
#define _TEXTTEMPLATOR_UTIL_H_

#include <cstddef>
#include <string>
#include <vector>


bool substr_eq(const std::string& substr, const std::string& text, std::size_t begin, std::size_t end);

std::vector<std::string> split(const std::string& text, char delim = ' ');

#endif // !_TEXTTEMPLATOR_UTIL_H_
