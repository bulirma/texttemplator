#include "texttemplator/Util.h"
#include <sstream>
#include <string>


bool substr_eq(const std::string& substr, const std::string& text, std::size_t begin, std::size_t end) {
    std::size_t text_length = text.size();
    if (substr.size() > text.size()) { return false; }
    if (end > text_length) { return false; }

    // check for text boundaries
    if (begin >= text_length) {
        throw "begin out of boundaries";
    }

    if (end - begin != substr.size()) { return false; }
    std::size_t substr_i = 0;
    for (std::size_t i = begin; i < end; ++i) {
        if (text[i] != substr[substr_i]) { return false; }
        ++substr_i;
    }
    return true;
}

std::vector<std::string> split(const std::string& text, char delim) {
    std::vector<std::string> tokens;
    std::stringstream stream(text);
    std::string token;

    while (std::getline(stream, token, delim)) {
        tokens.push_back(token);
    }

    return tokens;
}

std::string multiply_string(const std::string& text, std::int64_t n) {
    if (n < 1) { return ""; }
    std::string result = text;
    while (n > 1) {
        result.append(text);
        --n;
    }
    return result;
}

std::double_t float_mod(std::double_t dividend, std::double_t divisor) {
    std::int64_t quotient = static_cast<std::int64_t>(dividend / divisor);
    return dividend - quotient;
}

std::string str_full_replace(const std::string& text, const std::string& substring, const std::string& replacement) {
    std::string result = text;
    std::size_t i = 0;

    while ((i = result.find(substring, i)) != std::string::npos) {
        result.replace(i, substring.size(), replacement);
        i += replacement.size();
    }

    return result;
}
