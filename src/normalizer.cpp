#include "internal.h"
#include <cctype>

namespace ns {
std::string normalize(const std::string& input) {
    std::string output;
    output.reserve(input.size());
    for (unsigned char ch : input) {
        if (ch < 128) output.push_back(static_cast<char>(std::tolower(ch)));
        else output.push_back(static_cast<char>(ch));
    }
    return output;
}
}
