cmake_minimum_required(VERSION 3.20)
project(native_search VERSION 0.1.0 LANGUAGES CXX)

option(NATIVE_SEARCH_BUILD_TESTS "Build native search tests" ON)

add_library(native_search SHARED
    src/search_engine.cpp
    src/tokenizer.cpp
    src/normalizer.cpp
    src/index.cpp
    src/ranking.cpp
)

target_compile_features(native_search PUBLIC cxx_std_20)
target_include_directories(native_search
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
)
set_target_properties(native_search PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN YES
    VERSION ${PROJECT_VERSION}
    SOVERSION 0
)

if(MSVC)
    target_compile_options(native_search PRIVATE /W4 /permissive-)
else()
    target_compile_options(native_search PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(NATIVE_SEARCH_BUILD_TESTS)
    enable_testing()
    add_executable(search_tests tests/search_tests.cpp)
    target_compile_features(search_tests PRIVATE cxx_std_20)
    target_link_libraries(search_tests PRIVATE native_search)
    add_test(NAME search_tests COMMAND search_tests)
endif()
