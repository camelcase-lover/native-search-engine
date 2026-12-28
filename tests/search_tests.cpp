#include "search_engine.h"
#include <cassert>
#include <cstring>
#include <iostream>

int main() {
    auto engine = se_create();
    assert(engine != nullptr);

    assert(se_upsert(engine, "item-1", "Coffee beans Arabica 1kg dark roast") == 1);
    assert(se_upsert(engine, "item-2", "Green tea 500g") == 1);
    assert(se_upsert(engine, "item-3", "Coffee mug ceramic white") == 1);

    auto results = se_search(engine, "COFFEE", 10);
    assert(results != nullptr);
    assert(se_results_count(results) == 2);
    assert(std::strcmp(se_results_id(results, 0), "item-1") == 0);
    se_results_destroy(results);

    assert(se_upsert(engine, "item-2", "Coffee filter paper") == 1);
    results = se_search(engine, "filter", 10);
    assert(se_results_count(results) == 1);
    assert(std::strcmp(se_results_id(results, 0), "item-2") == 0);
    se_results_destroy(results);

    assert(se_remove(engine, "item-3") == 1);
    assert(se_remove(engine, "missing") == 0);
    se_destroy(engine);

    std::cout << "Success on test\n";
    return 0;
}
