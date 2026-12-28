#include "internal.h"
#include <algorithm>
#include <cmath>
#include <unordered_map>

namespace ns {
void Index::remove_from_postings(const std::string& id, const Document& doc) {
    for (const auto& token : doc.tokens) {
        auto posting = postings_.find(token);
        if (posting == postings_.end()) continue;
        posting->second.erase(id);
        if (posting->second.empty()) postings_.erase(posting);
    }
}

bool Index::upsert(const std::string& id, const std::string& text) {
    if (id.empty()) return false;
    Document doc{text, tokenize(text)};
    std::lock_guard lock(mutex_);
    if (auto old = documents_.find(id); old != documents_.end()) {
        remove_from_postings(id, old->second);
        documents_.erase(old);
    }
    std::unordered_set<std::string> unique(doc.tokens.begin(), doc.tokens.end());
    for (const auto& token : unique) postings_[token][id] = 1;
    documents_.emplace(id, std::move(doc));
    return true;
}

bool Index::remove(const std::string& id) {
    std::lock_guard lock(mutex_);
    auto it = documents_.find(id);
    if (it == documents_.end()) return false;
    remove_from_postings(id, it->second);
    documents_.erase(it);
    return true;
}

void Index::clear() {
    std::lock_guard lock(mutex_);
    documents_.clear();
    postings_.clear();
}

std::vector<SearchResult> Index::search(const std::string& query, std::size_t limit) const {
    const auto query_tokens = tokenize(query);
    if (query_tokens.empty() || limit == 0) return {};

    std::lock_guard lock(mutex_);
    std::unordered_map<std::string, double> scores;
    const double total_docs = static_cast<double>(documents_.size());

    for (const auto& term : query_tokens) {
        std::unordered_set<std::string> matched_docs;
        for (const auto& [indexed_term, posting] : postings_) {
            double weight = 0.0;
            if (indexed_term == term) weight = 4.0;
            else if (indexed_term.size() >= term.size() && indexed_term.compare(0, term.size(), term) == 0) weight = 2.0;
            else if (term.size() >= 4 && indexed_term.size() >= 4 && edit_distance_at_most_one(term, indexed_term) == 1) weight = 1.25;
            if (weight == 0.0) continue;

            const double df = static_cast<double>(posting.size());
            const double idf = std::log(1.0 + (total_docs - df + 0.5) / (df + 0.5));
            for (const auto& [id, _] : posting) {
                scores[id] += weight * idf;
                matched_docs.insert(id);
            }
        }
    }

    std::vector<SearchResult> results;
    results.reserve(scores.size());
    for (const auto& [id, score] : scores) results.push_back({id, score});
    std::sort(results.begin(), results.end(), [](const auto& a, const auto& b) {
        if (a.score != b.score) return a.score > b.score;
        return a.id < b.id;
    });
    if (results.size() > limit) results.resize(limit);
    return results;
}
}
