cmake_minimum_required(VERSION 3.10)
project(mini-lsm)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(include)

# Find all source files
file(GLOB SOURCES "src/*.cpp")

# Create the executable
add_executable(mini-lsm ${SOURCES})

# Create a library for testing purposes (optional but good practice)
add_library(mini-lsm-lib src/kvstore.cpp src/wal.cpp src/sstable_writer.cpp src/sstable_reader.cpp src/compactor.cpp src/iterator.cpp src/metrics.cpp)

# CLI tool
add_executable(mini-lsm-cli tools/cli.cpp)
target_link_libraries(mini-lsm-cli mini-lsm-lib)
target_include_directories(mini-lsm-cli PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Benchmark tool
add_executable(mini-lsm-benchmark tools/benchmark.cpp)
target_link_libraries(mini-lsm-benchmark mini-lsm-lib)
target_include_directories(mini-lsm-benchmark PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Add tests subdirectory
add_subdirectory(tests)
