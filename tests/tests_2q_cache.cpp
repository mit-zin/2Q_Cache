#include <gtest/gtest.h>
#include <stdint.h>
#include <vector>

#include "2q_cache.hpp"

struct page_t { char arr[256]; };

int    slow_get_page_int   (int key) { return key; }
float  slow_get_page_float (int key) { return static_cast<float>(key); }
page_t slow_get_page_page_t(int key) { page_t p = {.arr = {key}}; return p;}

struct test_data_t
{
    size_t size, num_of_elems;
    std::vector<int> elems;
    int hits;
};

template <typename T, typename F> int test_cache(test_data_t &test_data, F slow_get_page)
{
    int hits = 0;

    cache_2q_t<T, int> cache{test_data.size};
    for (size_t i = 0; i < test_data.num_of_elems; i++)
    {
        if (cache.lookup_update(test_data.elems[i], slow_get_page))
            hits++;
    }

    return hits;
}

TEST(e2e_tests, size_1)
{
    test_data_t test_data =
    {
        1,
        7,
        {1, 2, 2, 3, 2, 3, 3},
        2
    };

    int hits = test_cache<int>(test_data, slow_get_page_int);

    EXPECT_EQ(hits, test_data.hits);
}

TEST(e2e_tests, zero_size)
{
    test_data_t test_data =
    {
        0,
        7,
        {0, 3, -4, 10000, 3, 3, 0},
        0
    };

    int hits = test_cache<int>(test_data, slow_get_page_int);

    EXPECT_EQ(hits, test_data.hits);
}

TEST(e2e_tests, all_same)
{
    test_data_t test_data =
    {
        5,
        10,
        {42, 42, 42, 42, 42, 42, 42, 42, 42, 42},
        9
    };

    int hits = test_cache<int>(test_data, slow_get_page_int);

    EXPECT_EQ(hits, test_data.hits);
}

TEST(e2e_tests, all_different)
{
    test_data_t test_data =
    {
        10,
        10,
        {0, 1, 2, 3, 4, 5, 6, 7, 8, 9},
        0
    };

    int hits = test_cache<int>(test_data, slow_get_page_int);

    EXPECT_EQ(hits, test_data.hits);
}

TEST(e2e_tests, no_elems)
{
    test_data_t test_data =
    {
        10,
        0,
        {},
        0
    };

    int hits = test_cache<int>(test_data, slow_get_page_int);

    EXPECT_EQ(hits, test_data.hits);
}

TEST(e2e_tests, max_size)
{
    test_data_t test_data =
    {
        SIZE_MAX,
        10,
        {0, -1, 2, -3, 4, -5, 6, -7, 2, 0},
        2
    };

    int hits = test_cache<int>(test_data, slow_get_page_int);

    EXPECT_EQ(hits, test_data.hits);
}

TEST(e2e_tests, full_cache_1)
{
    test_data_t test_data =
    {
        16,
        28,
        {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 1, 2, 3, 4, 5, 6, 7, 8, 13, 14, 15, 16, 9, 10, 11, 12},
        0
    };

    int hits = test_cache<int>(test_data, slow_get_page_int);

    EXPECT_EQ(hits, test_data.hits);
}

TEST(e2e_tests, full_cache_2)
{
    test_data_t test_data =
    {
        16,
        30,
        {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 1, 2, 3, 4, 5, 6, 7, 8, 13, 14, 15, 16, 9, 10, 11, 12, 1, 12},
        2
    };

    int hits = test_cache<int>(test_data, slow_get_page_int);

    EXPECT_EQ(hits, test_data.hits);
}

TEST(e2e_tests, float_data)
{
    test_data_t test_data =
    {
        8,
        10,
        {1, 2, 3, 42, 1, -1, 42, 2, 2, 1},
        3
    };

    int hits = test_cache<float>(test_data, slow_get_page_float);

    EXPECT_EQ(hits, test_data.hits);
}

TEST(e2e_tests, page_t_data)
{
    test_data_t test_data =
    {
        8,
        5,
        {3, 1, 0, 3, 3},
        1
    };

    int hits = test_cache<page_t>(test_data, slow_get_page_page_t);

    EXPECT_EQ(hits, test_data.hits);
}

int main(int argc, char **argv)
{
    testing::InitGoogleTest(&argc, argv);

    return RUN_ALL_TESTS();
}
