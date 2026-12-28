#include "internal.h"
#include <algorithm>

namespace ns {
int edit_distance_at_most_one(const std::string& a, const std::string& b) {
    if (a == b) return 0;
    if (a.size() > b.size() + 1 || b.size() > a.size() + 1) return 2;
    std::size_t i = 0, j = 0;
    int edits = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i] == b[j]) { ++i; ++j; continue; }
        if (++edits > 1) return 2;
        if (a.size() > b.size()) ++i;
        else if (b.size() > a.size()) ++j;
        else { ++i; ++j; }
    }
    if (i < a.size() || j < b.size()) ++edits;
    return edits <= 1 ? edits : 2;
}
}
