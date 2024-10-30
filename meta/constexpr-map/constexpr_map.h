#pragma once

#include <utility>
template <class K, class V, int MaxSize = 8>
class ConstexprMap {
public:
    constexpr ConstexprMap() = default;

    constexpr V& operator[](const K& key) {
        for (int i = 0; i < size_; ++i) {
            if (data_[i].first == key) {
                return data_[i].second;
            }
        }
        data_[size_].first = key;
        data_[size_].second = V{};
        return data_[size_++].second;
    }

    constexpr const V& operator[](const K& key) const {
        for (int i = 0; i < size_; ++i) {
            if (data_[i].first == key) {
                return data_[i].second;
            }
        }
        return data_[0].second;
    }

    constexpr bool Erase(const K& key) {
        for (int i = 0; i < size_; ++i) {
            if (data_[i].first == key) {
                data_[i].first = K{};
                data_[i].second = V{};
                for (int j = i + 1; j < size_; ++j) {
                    std::swap(data_[j - 1].first, data_[j].first);
                    std::swap(data_[j - 1].second, data_[j].second);
                }
                --size_;
                return true;
            }
        }
        return false;
    }

    constexpr bool Find(const K& key) const {
        for (int i = 0; i < size_; ++i) {
            if (data_[i].first == key) {
                return true;
            }
        }
        return false;
    }

    constexpr size_t Size() const {
        return size_;
    }

    constexpr std::pair<K, V>& GetByIndex(size_t pos) {
        return data_[pos];
    }

    constexpr const std::pair<K, V>& GetByIndex(size_t pos) const {
        return data_[pos];
    }

    std::pair<K, V> data_[MaxSize];
    int size_ = 0;
};
