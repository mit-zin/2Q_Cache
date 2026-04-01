enable_testing()

find_package(GTest REQUIRED)
include(GoogleTest)

add_executable(tests_2q_cache tests_2q_cache.cpp)
target_link_libraries(tests_2q_cache PRIVATE GTest::gtest_main)

gtest_discover_tests(tests_2q_cache)

add_executable(tests_ideal_cache tests_ideal_cache.cpp)
target_link_libraries(tests_ideal_cache PRIVATE GTest::gtest_main)

gtest_discover_tests(tests_ideal_cache)
