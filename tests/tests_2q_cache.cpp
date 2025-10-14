#include <gtest/gtest.h>
#include <vector>

#include "2q_cache.hpp"

int slow_get_page(int key)
{
    return key;
}

template <typename T> struct test_data_t
{
    size_t size, num_of_elems;
    std::vector<T> elems;
    int hits;
};

template <typename T> int test_cache(test_data_t<T> &test_data)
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

TEST(tests, zero_size)
{
    /*size_t size = 0;
    const size_t num_of_elems = 7;
    int elems[num_of_elems] = {0, 3, -4, 10000, 3, 3, 0};
    int hits = 0;*/
    test_data_t<int> test_data =
    {
        0,
        7,
        {0, 3, -4, 10000, 3, 3, 0},
        0
    };

    /*cache_2q_t<int, int> cache{size};
    for (size_t i = 0; i < num_of_elems; i++)
    {
        if (cache.lookup_update(elems[i], slow_get_page))
            hits++;
    }*/

    EXPECT_EQ(test_cache(test_data), test_data.hits);
}

int main(int argc, char **argv)
{
    testing::InitGoogleTest(&argc, argv);

    return RUN_ALL_TESTS();
}
