#pragma once

#include <cstddef>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace ns {
std::string normalize(const std::string& input);
std::vector<std::string> tokenize(const std::string& input);
int edit_distance_at_most_one(const std::string& a, const std::string& b);

struct Document {
    std::string text;
    std::vector<std::string> tokens;
};

struct SearchResult {
    std::string id;
    double score{};
};

class Index {
public:
    bool upsert(const std::string& id, const std::string& text);
    bool remove(const std::string& id);
    void clear();
    std::vector<SearchResult> search(const std::string& query, std::size_t limit) const;
private:
    void remove_from_postings(const std::string& id, const Document& doc);
    mutable std::mutex mutex_;
    std::unordered_map<std::string, Document> documents_;
    std::unordered_map<std::string, std::unordered_map<std::string, std::size_t>> postings_;
};

struct Engine { Index index; };
struct Results { std::vector<SearchResult> items; };
}
