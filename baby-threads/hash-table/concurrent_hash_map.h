#pragma once

#include <atomic>
#include <cstddef>
#include <iostream>
#include <list>
#include <stdexcept>
#include <mutex>
#include <functional>
#include <vector>

template <class K, class V, class Hash = std::hash<K>>
class ConcurrentHashMap {
public:
    ConcurrentHashMap(const Hash& hasher = Hash()) : ConcurrentHashMap(kUndefinedSize, hasher) {
    }

    explicit ConcurrentHashMap(int expected_size, const Hash& hasher = Hash())
        : ConcurrentHashMap(expected_size, kDefaultConcurrencyLevel, hasher) {
    }

    ConcurrentHashMap(int expected_size, int expected_threads_count, const Hash& hasher = Hash())
        : num_shards_(expected_threads_count),
          hasher_(hasher),
          table_(expected_size == kUndefinedSize
                     ? expected_threads_count
                     : (expected_size / expected_threads_count + 1) * expected_threads_count),
          mutex_(expected_threads_count),
          sz_(0),
          rehashing_(false) {
    }

    bool Insert(const K& key, const V& value) {
        size_t mutex_idx = GetMutexIndex(key);
        bool needs_rehash = false;
        {
            std::lock_guard<std::mutex> lock(mutex_[mutex_idx]);
            size_t i = GetTableIndex(key);

            auto& bucket = table_[i];
            for (auto it = bucket.begin(); it != bucket.end(); ++it) {
                if (it->first == key) {
                    return false;
                }
                if (it->first > key) {
                    bucket.emplace(it, key, value);
                    sz_.fetch_add(1);
                    if (LoadFactor() > kMaxLoadFactor) {
                        needs_rehash = true;
                    }
                    return true;
                }
            }
            bucket.emplace_back(key, value);
            sz_.fetch_add(1);
            if (LoadFactor() > kMaxLoadFactor) {
                needs_rehash = true;
            }
        }

        if (!rehashing_.test_and_set() && needs_rehash) {
            Rehash();
        }
        rehashing_.clear();

        return true;
    }

    bool Erase(const K& key) {
        size_t mutex_idx = GetMutexIndex(key);
        {
            std::lock_guard<std::mutex> lock(mutex_[mutex_idx]);
            size_t i = GetTableIndex(key);
            auto& bucket = table_[i];
            for (auto it = bucket.begin(); it != bucket.end(); ++it) {
                if (it->first == key) {
                    sz_.fetch_sub(1);
                    bucket.erase(it);
                    return true;
                }
            }
        }
        return false;
    }

    void Clear() {
        for (size_t i = 0; i < num_shards_; ++i) {
            mutex_[i].lock();
        }
        for (auto& bucket : table_) {
            bucket.clear();
        }
        sz_.exchange(0);
        for (size_t i = num_shards_; i > 0; --i) {
            mutex_[i - 1].unlock();
        }
    }

    std::pair<bool, V> Find(const K& key) const {
        size_t mutex_idx = GetMutexIndex(key);
        {
            std::lock_guard<std::mutex> lock(mutex_[mutex_idx]);
            size_t i = GetTableIndex(key);

            const auto& bucket = table_[i];
            for (const auto& pair : bucket) {
                if (pair.first == key) {
                    return std::make_pair(true, pair.second);
                }
                if (pair.first > key) {
                    break;
                }
            }
        }
        return std::make_pair(false, V());
    }

    const V At(const K& key) const {
        size_t mutex_idx = GetMutexIndex(key);
        {
            std::lock_guard<std::mutex> lock(mutex_[mutex_idx]);
            size_t i = GetTableIndex(key);
            const auto& bucket = table_[i];
            for (const auto& pair : bucket) {
                if (pair.first == key) {
                    return pair.second;
                }
                if (pair.first > key) {
                    break;
                }
            }
        }
        throw std::out_of_range("out of range");
    }

    size_t Size() const {
        return sz_.load();
    }

    static const int kDefaultConcurrencyLevel;
    static const int kUndefinedSize;

private:
    float LoadFactor() const {
        return static_cast<float>(sz_.load()) / table_.size();
    }

    void Rehash() {
        for (size_t i = 0; i < num_shards_; ++i) {
            mutex_[i].lock();
        }
        std::vector<std::list<std::pair<K, V>>> table(table_.size() * 2);

        for (const auto& bucket : table_) {
            for (const auto& el : bucket) {
                size_t new_idx = hasher_(el.first) % table.size();
                table[new_idx].emplace_back(el);
            }
        }
        table_.swap(table);

        for (size_t i = num_shards_; i > 0; --i) {
            mutex_[i - 1].unlock();
        }
    }

    size_t GetMutexIndex(const K& key) const {
        return hasher_(key) % num_shards_;
    }

    size_t GetTableIndex(const K& key) const {
        return hasher_(key) % table_.size();
    }

    size_t num_shards_;
    Hash hasher_;
    std::vector<std::list<std::pair<K, V>>> table_;
    mutable std::vector<std::mutex> mutex_;
    std::atomic<size_t> sz_;
    std::atomic_flag rehashing_;

    static constexpr float kMaxLoadFactor = 1.0;
};

template <class K, class V, class Hash>
const int ConcurrentHashMap<K, V, Hash>::kDefaultConcurrencyLevel = 8;

template <class K, class V, class Hash>
const int ConcurrentHashMap<K, V, Hash>::kUndefinedSize = -1;
