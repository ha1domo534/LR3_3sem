cmake_minimum_required(VERSION 3.20)
project(LR3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(LR3_COVERAGE "Сборка с инструментированием покрытия (clang)" OFF)
option(LR3_BENCHMARKS "Собирать бенчмарки Google Benchmark" ON)

if(LR3_COVERAGE)
    add_compile_options(-fprofile-instr-generate -fcoverage-mapping -O0 -g)
    add_link_options(-fprofile-instr-generate)
endif()

add_library(ds STATIC
    src/container.cpp src/array.cpp src/singly_list.cpp src/doubly_list.cpp
    src/stack.cpp src/queue.cpp src/hash_table.cpp src/complete_binary_tree.cpp)
target_include_directories(ds PUBLIC include)
target_compile_options(ds PRIVATE -Wall -Wextra -Wpedantic)

add_executable(demo app/demo.cpp)
target_link_libraries(demo PRIVATE ds)

# --- Google Test и Google Benchmark скачиваются при первой настройке ---
include(FetchContent)
FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(ds_tests
    tests/array_test.cpp tests/list_test.cpp tests/stack_queue_test.cpp
    tests/hash_table_test.cpp tests/tree_test.cpp tests/serialization_test.cpp)
target_link_libraries(ds_tests PRIVATE ds GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(ds_tests)

if(LR3_BENCHMARKS AND NOT LR3_COVERAGE)
    FetchContent_Declare(benchmark
        URL https://github.com/google/benchmark/archive/refs/tags/v1.9.1.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
    set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
    set(BENCHMARK_ENABLE_GTEST_TESTS OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(benchmark)
    add_executable(ds_bench bench/ds_bench.cpp)
    target_link_libraries(ds_bench PRIVATE ds benchmark::benchmark_main)
endif()
