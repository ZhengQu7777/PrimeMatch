cmake_minimum_required(VERSION 3.10)

project(FilterMatch)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

# find_package(GMP MODULE REQUIRED)

find_path(GMP_INCLUDE_DIRS gmp.h)

# Find the library file
find_library(GMP_LIBRARIES NAMES gmp)

# Check if both were found and report an error if not
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(GMP DEFAULT_MSG GMP_LIBRARIES GMP_INCLUDE_DIRS)

add_library(filtermatch_lib 
    src/equality_algorithm.cpp
    src/comparison_algorithm.cpp
    src/protocol_executor.cpp
    src/utils.cpp
    )

target_include_directories(filtermatch_lib PUBLIC src)
target_link_libraries(filtermatch_lib PRIVATE ${GMP_LIBRARIES} Threads::Threads)

add_executable(filtermatch_main src/main.cpp)


target_link_libraries(filtermatch_main PRIVATE filtermatch_lib)

find_package(GTest REQUIRED)

add_executable(run_algorithm_tests test/test_algorithm.cpp)

target_link_libraries(run_algorithm_tests PRIVATE filtermatch_lib GTest::gtest_main)