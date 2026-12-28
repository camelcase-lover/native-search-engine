#include "internal.h"
#include <cctype>

namespace ns {
std::vector<std::string> tokenize(const std::string& input) {
    const std::string value = normalize(input);
    std::vector<std::string> tokens;
    std::string current;
    for (unsigned char ch : value) {
        const bool token_char = std::isalnum(ch) || ch >= 128;
        if (token_char) current.push_back(static_cast<char>(ch));
        else if (!current.empty()) {
            tokens.push_back(std::move(current));
            current.clear();
        }
    }
    if (!current.empty()) tokens.push_back(std::move(current));
    return tokens;
}
}
