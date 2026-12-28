#ifndef NATIVE_SEARCH_ENGINE_H
#define NATIVE_SEARCH_ENGINE_H

#include <stddef.h>

#if defined(_WIN32)
  #if defined(NATIVE_SEARCH_BUILD)
    #define SE_API __declspec(dllexport)
  #else
    #define SE_API __declspec(dllimport)
  #endif
#else
  #define SE_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef void* se_engine_t;
typedef void* se_results_t;

SE_API se_engine_t se_create(void);
SE_API void se_destroy(se_engine_t engine);

SE_API int se_upsert(se_engine_t engine, const char* document_id, const char* text);
SE_API int se_remove(se_engine_t engine, const char* document_id);
SE_API void se_clear(se_engine_t engine);

SE_API se_results_t se_search(se_engine_t engine, const char* query, size_t limit);
SE_API size_t se_results_count(se_results_t results);
SE_API const char* se_results_id(se_results_t results, size_t index);
SE_API double se_results_score(se_results_t results, size_t index);
SE_API void se_results_destroy(se_results_t results);

#ifdef __cplusplus
}
#endif
#endif
