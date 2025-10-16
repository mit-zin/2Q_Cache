#ifndef _2Q_CACHE_HPP
#define _2Q_CACHE_HPP

#include <list>
#include <unordered_map>

template <typename T, typename KeyT>
class cache_lru_t
{
    size_t size_;

    using List_t = std::list<std::pair<KeyT, T>>;
    using ListIter = typename List_t::iterator;

    List_t list_;

    std::unordered_map<KeyT, ListIter> hash_;

public:
    cache_lru_t(size_t size) : size_(size) {}

    bool lookup_update(KeyT key)
    {
        auto list_iter = hash_.find(key);
        if (list_iter != hash_.end())
        {
            list_.splice(list_.begin(), list_, list_iter->second);
            return true;
        }
        return false;
    }

    template <typename F> void insert(KeyT key, F slow_get_page)
    {
        if (list_.size() == size_)
        {
            hash_.erase(list_.back().first);
            list_.pop_back();
        }
        list_.emplace_front(key, slow_get_page(key));
        hash_.emplace(key, list_.begin());
    }
};

template <typename T, typename KeyT>
class cache_2q_t
{
    size_t total_size_, in_size_, out_size_;

    using List_t = std::list<std::pair<KeyT, T>>;
    using ListIter = typename List_t::iterator;
    using KeyListIter = typename std::list<KeyT>::iterator;

    List_t fifo_in_;
    std::list<KeyT> fifo_out_;

    std::unordered_map<KeyT, ListIter> hash_in_;
    std::unordered_map<KeyT, KeyListIter> hash_out_;

    cache_lru_t<T, KeyT> lru_;

    void insert_in_fifo_out(KeyT key)
    {
        if (fifo_out_.size() == out_size_)
        {
            hash_out_.erase(fifo_out_.back());
            fifo_out_.pop_back();
        }
        fifo_out_.emplace_front(key);
        hash_out_.emplace(key, fifo_out_.begin());
    }

public:
    cache_2q_t(size_t total_size) :
        total_size_(total_size),
        in_size_(total_size_  / 4 + total_size_ % 4 / 2),
        out_size_(total_size_ / 2 + total_size_ % 2),
        lru_(total_size_ - in_size_) {}

    template <typename F> bool lookup_update(KeyT key, F slow_get_page)
    {
        if (!total_size_)
            return false;

        if (hash_in_.contains(key)) // if found in fifo_in, do nothing
            return true;

        if (lru_.lookup_update(key)) // found in lru
            return true;

        if (hash_out_.find(key) != hash_out_.end())
        {
            // found in fifo_out, move to lru

            lru_.insert(key, slow_get_page);
            return false;
        }

        // not found
        if (in_size_ == 0)
        {
            insert_in_fifo_out(key);
            return false;
        }
        if (fifo_in_.size() == in_size_)
        {
            // fifo_in is full

            insert_in_fifo_out(fifo_in_.back().first);
            hash_in_.erase(fifo_in_.back().first);
            fifo_in_.pop_back();
        }
        fifo_in_.emplace_front(key, slow_get_page(key));
        hash_in_.emplace(key, fifo_in_.begin());

        return false;
    }
};

#endif
