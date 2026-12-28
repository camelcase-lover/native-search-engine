# native_search

A small C++20 in-memory search library exposed through a stable C ABI for Dart FFI.

## Build and test (Linux and Windows)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

The shared library will be produced in `build/` (typically `libnative_search.so`).

## C ABI

- `se_create` / `se_destroy`: engine lifecycle.
- `se_upsert`: add or replace a document. Pass its ID and concatenated searchable field text.
- `se_remove`: remove a document.
- `se_clear`: remove all documents.
- `se_search`: search and return a result handle.
- `se_results_count`, `se_results_id`, `se_results_score`: inspect results.
- `se_results_destroy`: release result memory.

Always destroy each search result handle after reading it. Keep the engine alive while using it. Do not retain pointers returned by `se_results_id` after destroying the result handle.

## Search behavior

Search is case-insensitive for ASCII, token-based, and supports exact, prefix, and one-edit fuzzy token matches. UTF-8 bytes are preserved as token characters, but full Unicode case folding, accent normalization, stemming, phrase search, and advanced typo correction are not implemented yet.

The engine is in-memory: after application restart, repopulate it from your API data. Build a separate native binary for each target platform and architecture. The `platform/` directories are reserved for platform build scripts/toolchain files.
