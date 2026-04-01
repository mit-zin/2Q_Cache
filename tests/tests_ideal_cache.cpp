#include <gtest/gtest.h>

#include <ideal_cache.hpp>
#include <vector>

int slow_get_page(int key) { return key; }

TEST(requests, requests_didnt_run_out)
{
    ideal_cache_t<int, int> cache{5};
    std::vector<int> input = {1, 2, 3, 4, 5, 6};

    cache.input_requests(input);
    bool res = cache.requests_ran_out();

    EXPECT_EQ(res, false);
}

TEST(requests, requests_ran_out)
{
    ideal_cache_t<int, int> cache{5};
    std::vector<int> input = {1, 2, 3, 4, 5, 6};

    cache.input_requests(input);
    for (int i = 0; i < 7; i++)
        cache.look_up_update(slow_get_page);

    bool res = cache.requests_ran_out();

    EXPECT_EQ(res, true);
}

int main(int argc, char **argv)
{
    testing::InitGoogleTest(&argc, argv);

    return RUN_ALL_TESTS();
}
