cmake_minimum_required(VERSION 3.20)

project(2q_cache)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(2q_cache source/2q_cache.cpp)
add_executable(ideal_cache source/ideal_cache.cpp)

include_directories(include)

find_package(GTest)

enable_testing()

add_executable(tests_2q_cache tests/tests_2q_cache.cpp)

target_link_libraries(tests_2q_cache GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(tests_2q_cache)
