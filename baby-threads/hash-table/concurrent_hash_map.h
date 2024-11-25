#pragma once

#include <atomic>
#include <cstddef>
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
        : table_(expected_size == kUndefinedSize ? expected_threads_count : expected_size),
          mutex_(expected_size == kUndefinedSize ? expected_threads_count : expected_size),
          hasher_(hasher),
          num_shards_(expected_size == kUndefinedSize ? expected_threads_count : expected_size),
          mutex_table_(),
          sz_(0) {
    }

    bool Insert(const K& key, const V& value) {
        Rehash();
        size_t mutex_idx = GetMutexIndex(key);
        std::unique_lock<std::mutex> lock(mutex_[mutex_idx]);
        size_t i = GetTableIndex(key);

        for (const auto& pair : table_[i]) {
            if (pair.first == key) {
                return false;
            }
        }

        sz_.fetch_add(1);
        table_[i].emplace_back(key, value);

        return true;
    }

    bool Erase(const K& key) {
        size_t mutex_idx = GetMutexIndex(key);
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
        return false;
    }

    void Clear() {
        std::vector<std::unique_lock<std::mutex>> locks;
        locks.reserve(mutex_.size());
        for (auto& mtx : mutex_) {
            locks.emplace_back(mtx);
        }
        for (auto& bucket : table_) {
            bucket.clear();
        }
        sz_.exchange(0);
    }

    std::pair<bool, V> Find(const K& key) const {
        size_t mutex_idx = GetMutexIndex(key);
        std::lock_guard<std::mutex> lock(mutex_[mutex_idx]);
        size_t i = GetTableIndex(key);

        for (const auto& pair : table_[i]) {
            if (pair.first == key) {
                return std::make_pair(true, pair.second);
            }
        }
        return std::make_pair(false, V());
    }

    const V At(const K& key) const {
        size_t mutex_idx = GetMutexIndex(key);
        std::lock_guard<std::mutex> lock(mutex_[mutex_idx]);
        size_t i = GetTableIndex(key);

        for (const auto& pair : table_[i]) {
            if (pair.first == key) {
                return pair.second;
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
        std::lock_guard<std::mutex> lock(mutex_table_);
        return static_cast<float>(sz_.load()) / table_.size();
    }

    void Rehash() {
        if (LoadFactor() < kMaxLoadFactor) {
            return;
        }
        std::vector<std::unique_lock<std::mutex>> locks;
        locks.reserve(num_shards_);
        for (auto& mtx : mutex_) {
            locks.emplace_back(mtx);
        }

        if (LoadFactor() < kMaxLoadFactor) {
            return;
        }
        std::vector<std::list<std::pair<K, V>>> table(table_.size() * 2);

        for (const auto& bucket : table_) {
            for (const auto& el : bucket) {
                size_t new_idx = hasher_(el.first) % table.size();
                table[new_idx].push_back(el);
            }
        }

        std::lock_guard<std::mutex> lock(mutex_table_);
        table_.swap(table);
    }

    size_t GetMutexIndex(const K& key) const {
        return hasher_(key) % num_shards_;
    }

    size_t GetTableIndex(const K& key) const {
        std::lock_guard<std::mutex> lock(mutex_table_);
        return hasher_(key) % table_.size();
    }

    std::vector<std::list<std::pair<K, V>>> table_;
    mutable std::vector<std::mutex> mutex_;
    Hash hasher_;
    size_t num_shards_;
    mutable std::mutex mutex_table_;
    std::atomic<size_t> sz_;

    static constexpr float kMaxLoadFactor = 1.0;
};

template <class K, class V, class Hash>
const int ConcurrentHashMap<K, V, Hash>::kDefaultConcurrencyLevel = 8;

template <class K, class V, class Hash>
const int ConcurrentHashMap<K, V, Hash>::kUndefinedSize = -1;
