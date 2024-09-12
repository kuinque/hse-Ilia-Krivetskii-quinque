#include "lru_cache.h"

LruCache::LruCache(size_t max_size) : max_size_(max_size) {
    Reduce();
}

void LruCache::Set(const std::string& key, const std::string& value) {
    if (cache_map_.contains(key)) {
        cache_list_.erase(cache_map_[key]);
    }
    std::shared_ptr<std::string> item_val(new std::string(value));
    AddItem(std::make_pair(key, item_val));
    Reduce();
}

bool LruCache::Get(const std::string& key, std::string* value) {
    if (!cache_map_.contains(key)) {
        return false;
    }
    auto item = *(cache_map_[key]);
    *value = *item.second;
    cache_list_.erase(cache_map_[key]);
    AddItem(item);
    return true;
}

void LruCache::Reduce() {
    while (cache_list_.size() > max_size_) {
        cache_map_.erase(cache_map_.find(cache_list_.begin()->first));
        cache_list_.erase(cache_list_.begin());
    }
}

void LruCache::AddItem(const std::pair<const std::string, std::shared_ptr<std::string>>& item) {
    cache_list_.push_back(item);
    cache_map_[item.first] = std::prev(cache_list_.end());
}
