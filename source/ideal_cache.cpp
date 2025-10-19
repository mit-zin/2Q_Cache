#include <iostream>

#include <ideal_cache.hpp>
#include <vector>

int slow_get_page(int key)
{
    return key;
}

int main()
{
    size_t num_of_elems, cache_size;

    std::cin >> cache_size >> num_of_elems;

    ideal_cache_t<int, int> ideal_cache{cache_size};

    std::vector<int> input;
    for (size_t i = 0; i < num_of_elems; i++)
    {
        int elem;
        std::cin >> elem;
        input.push_back(elem);
    }
    ideal_cache.input_requests(input);

    int hits = 0;
    for (size_t i = 0; i < num_of_elems; i++)
        if (ideal_cache.look_up_update(slow_get_page))
            hits++;

    std::cout << hits << std::endl;

    return 0;
}
