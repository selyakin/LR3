option(LR3_BUILD_BENCHMARKS "Build Google Benchmark measurements" OFF)
if(NOT LR3_BUILD_BENCHMARKS)
    return()
endif()

include(FetchContent)

set(BENCHMARK_ENABLE_TESTING OFF)
set(BENCHMARK_ENABLE_INSTALL OFF)
set(BENCHMARK_ENABLE_WERROR OFF)
FetchContent_Declare(
    googlebenchmark
    URL https://codeload.github.com/google/benchmark/zip/refs/tags/v1.9.4
    URL_HASH SHA256=7a273667fbc23480df1306f82bdb960672811dd29a0342bb34e14040307cf820
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googlebenchmark)

add_executable(lr3_benchmarks benchmarks/main.cpp)
target_link_libraries(lr3_benchmarks PRIVATE adt benchmark::benchmark_main)
set_target_properties(lr3_benchmarks PROPERTIES CXX_EXTENSIONS OFF)
