#include <iostream>

#include <2q_cache.hpp>

int slow_get_page(int key)
{
    return key;
}

int main()
{
    int hits = 0;
    size_t num_of_elems, cache_size;

    std::cin >> cache_size >> num_of_elems;

    cache_2q_t<int, int> cache{cache_size};

    for (size_t i = 0; i < num_of_elems; i++)
    {
        int elem;
        std::cin >> elem;

        if (cache.lookup_update(elem, slow_get_page))
            hits++;
    }

    std::cout << hits << std::endl;

    return 0;
}
