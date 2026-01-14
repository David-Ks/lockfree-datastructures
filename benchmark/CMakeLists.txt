add_executable(benchmark
    src/main.cpp
)

target_include_directories(benchmark
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(benchmark PRIVATE lockfree)

add_custom_target(
    perf_run
    COMMAND perf stat -e cache-misses,cache-references $<TARGET_FILE:benchmark>
    DEPENDS benchmark
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running perf stat on benchmark"
)
