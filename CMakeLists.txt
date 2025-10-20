cmake_minimum_required(VERSION 3.20)

project(2q_cache)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(2q_cache source/2q_cache.cpp)
add_executable(ideal_cache source/ideal_cache.cpp)

include_directories(include)

option(TESTS "Build tests" ON)
if (TESTS)
    add_subdirectory(tests)
endif()

