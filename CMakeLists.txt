cmake_minimum_required(VERSION 3.16)

project(PrimeMatch 
    VERSION 1.0.0
    DESCRIPTION "Prime Match Protocol 4.2 C++ Implementation"
    LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler-specific options
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -pedantic")
    set(CMAKE_CXX_FLAGS_DEBUG "-g -DDEBUG")
    set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG")
endif()

# Include directories
include_directories(src)

# Source files
set(PRIME_MATCH_SOURCES
    src/secret_sharing.cpp
    src/coin_tossing.cpp
    src/comparison_algorithms.cpp
    src/protocol_executor.cpp
    src/performance_test.cpp
    src/network_communication.cpp
)

# Header files (for IDE support)
set(PRIME_MATCH_HEADERS
    src/common_types.hpp
    src/secret_sharing.hpp
    src/coin_tossing.hpp
    src/comparison_algorithms.hpp
    src/protocol_executor.hpp
    src/performance_test.hpp
    src/network_communication.hpp
)

# Create library for the Prime Match implementation
add_library(primematch_lib STATIC 
    ${PRIME_MATCH_SOURCES}
    ${PRIME_MATCH_HEADERS}
)

# Main demo executable
add_executable(prime_match_demo
    src/main.cpp
)

# Link the library
target_link_libraries(prime_match_demo primematch_lib)

# party_simulation.cpp removed - functionality integrated into main.cpp

# Link pthread if needed
find_package(Threads REQUIRED)
target_link_libraries(prime_match_demo Threads::Threads)

# Platform-specific networking libraries
if(WIN32)
    target_link_libraries(prime_match_demo ws2_32)
endif()

# Set output directory
set_target_properties(prime_match_demo
    PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# Add custom targets for convenience
add_custom_target(run_demo
    COMMAND $<TARGET_FILE:prime_match_demo>
    DEPENDS prime_match_demo
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Running Prime Match demo"
)

# run_party_sim target removed - use run_demo with --party option

# Performance testing targets
add_custom_target(run_benchmarks
    COMMAND $<TARGET_FILE:prime_match_demo> --benchmark
    DEPENDS prime_match_demo
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Running full performance benchmarks (reproduces paper results)"
)

add_custom_target(run_quick_perf
    COMMAND $<TARGET_FILE:prime_match_demo> --perf-quick
    DEPENDS prime_match_demo
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Running quick performance test (100, 200, 10000 symbols)"
)

add_custom_target(run_perf_100
    COMMAND $<TARGET_FILE:prime_match_demo> --perf-test 100
    DEPENDS prime_match_demo
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Running performance test for 100 symbols"
)

add_custom_target(run_perf_10k
    COMMAND $<TARGET_FILE:prime_match_demo> --perf-test 10000
    DEPENDS prime_match_demo
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Running performance test for 10000 symbols"
)

# Install rules (optional)
install(TARGETS prime_match_demo
    RUNTIME DESTINATION bin
)

install(FILES ${PRIME_MATCH_HEADERS}
    DESTINATION include/primematch
)

# Print build information
message(STATUS "Prime Match Protocol 4.2 - CMake Configuration")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")