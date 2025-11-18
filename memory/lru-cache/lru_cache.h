#pragma once

#include <memory>
#include <list>
#include <string>
#include <unordered_map>
#include <utility>

class LruCache {
public:
    LruCache(size_t max_size);

    void Set(const std::string& key, const std::string& value);

    bool Get(const std::string& key, std::string* value);

private:
    void Reduce();

    void AddItem(const std::pair<const std::string, std::shared_ptr<std::string>>& item);

private:
    size_t max_size_;
    std::list<std::pair<const std::string, std::shared_ptr<std::string>>> cache_list_;
    std::unordered_map<
        std::string,
        std::list<std::pair<const std::string, std::shared_ptr<std::string>>>::iterator>
        cache_map_;
};
