#define NATIVE_SEARCH_BUILD
#include "search_engine.h"
#include "internal.h"
#include <new>

extern "C" {
se_engine_t se_create(void) {
    try { return new ns::Engine(); } catch (...) { return nullptr; }
}

void se_destroy(se_engine_t engine) {
    delete static_cast<ns::Engine*>(engine);
}

int se_upsert(se_engine_t engine, const char* document_id, const char* text) {
    if (!engine || !document_id || !text) return 0;
    try { return static_cast<ns::Engine*>(engine)->index.upsert(document_id, text) ? 1 : 0; }
    catch (...) { return 0; }
}

int se_remove(se_engine_t engine, const char* document_id) {
    if (!engine || !document_id) return 0;
    try { return static_cast<ns::Engine*>(engine)->index.remove(document_id) ? 1 : 0; }
    catch (...) { return 0; }
}

void se_clear(se_engine_t engine) {
    if (engine) static_cast<ns::Engine*>(engine)->index.clear();
}

se_results_t se_search(se_engine_t engine, const char* query, size_t limit) {
    if (!engine || !query) return nullptr;
    try {
        auto* results = new ns::Results();
        results->items = static_cast<ns::Engine*>(engine)->index.search(query, limit);
        return results;
    } catch (...) { return nullptr; }
}

size_t se_results_count(se_results_t results) {
    return results ? static_cast<ns::Results*>(results)->items.size() : 0;
}

const char* se_results_id(se_results_t results, size_t index) {
    if (!results) return nullptr;
    const auto& items = static_cast<ns::Results*>(results)->items;
    return index < items.size() ? items[index].id.c_str() : nullptr;
}

double se_results_score(se_results_t results, size_t index) {
    if (!results) return 0.0;
    const auto& items = static_cast<ns::Results*>(results)->items;
    return index < items.size() ? items[index].score : 0.0;
}

void se_results_destroy(se_results_t results) {
    delete static_cast<ns::Results*>(results);
}
}
