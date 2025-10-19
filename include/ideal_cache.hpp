#ifndef IDEAL_CAHE_HPP
#define IDEAL_CAHE_HPP

#include <list>
#include <stdint.h>
#include <vector>
#include <unordered_map>

template <typename T, typename KeyT> class ideal_cache_t
{
    size_t size_;

    std::vector<std::pair<KeyT, size_t>> requests_;
    size_t request_num_;

    struct List_elem_t
    {
        KeyT key;
        T elem;
        size_t next_elem_num;
    };

    using List_t = std::list<List_elem_t>;
    using ListIter = typename List_t::iterator;

    List_t list_;

    std::unordered_map<KeyT, ListIter> hash_;

    /*template <typename F> void insert(KeyT key, size_t next_elem_num, F slow_get_page)
    {
        for (auto list_iter = list_.begin(); list_iter != list_.end(); list_iter++)
        {
            if (list_iter->next_elem_num > next_elem_num)
            {
                list_.emplace(list_iter, key, slow_get_page(key));
                hash_.emplace(key, --list_iter);
                return;
            }
        }
        list_.emplace_back(key, slow_get_page(key));
        hash_.emplace(key, --list_.end());
    }*/
    KeyT find_latest(size_t next_req_num, KeyT key)
    {
        size_t max_next_req_num = next_req_num;
        KeyT latest_key = key;

        for (auto list_iter = list_.begin(); list_iter != list_.end(); list_iter++)
        {
            if (list_iter->next_elem_num > max_next_req_num)
            {
                max_next_req_num = list_iter->next_elem_num;
                latest_key = list_iter->key;
            }
        }
        //std::cout << latest_key << std::endl;
        return latest_key;
    }

public:
    ideal_cache_t(size_t size) : size_(size) { request_num_ = 0; }

    bool requests_ran_out()
    {
        return request_num_ >= requests_.size();
    }

    void append_request(KeyT request)
    {
        requests_.push_back(std::make_pair(request, SIZE_MAX));

        size_t size = requests_.size();
        for (size_t i = size; i > 0; i--)
        {
            if (size > 1 && requests_[i-1].first == request)
            {
                requests_[i-1].second = size - 1;
                break;
            }
        }
    }

    void input_requests(const std::vector<KeyT> &requests)
    {
        for (size_t i = 0; i < requests.size(); i++)
            append_request(requests[i]);
    }

    template <typename F> bool look_up_update(F slow_get_page)
    {
        if (requests_ran_out())
            return false;

        KeyT key = requests_[request_num_].first;
        size_t next_req_num = requests_[request_num_].second;
        bool result;

        auto hit = hash_.find(key);

        if (hit == hash_.end())
        {
            if (list_.size() == size_)
            {
                KeyT latest_key = find_latest(next_req_num, key);
                if (latest_key != key)
                {
                    list_.erase(hash_.find(latest_key)->second);
                    hash_.erase(latest_key);
                    //insert(key, next_req_num, slow_get_page);
                    list_.emplace_front(key, slow_get_page(key));
                    hash_.emplace(key, list_.begin());
                }
            }
            else
            {
                list_.emplace_front(key, slow_get_page(key));
                hash_.emplace(key, list_.begin());
            }

            result = false;
        }
        else
        {
            hit->second->next_elem_num = next_req_num;
            result = true;
        }
        //std::cout << list_.size() << std::endl;
        request_num_++;
        return result;
    }
};

#endif

