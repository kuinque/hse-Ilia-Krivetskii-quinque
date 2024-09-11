#pragma once

#include <map>
#include <memory>
#include <vector>
#include <string>

using std::string;

std::vector<std::unique_ptr<string>> Duplicate(const std::vector<std::shared_ptr<string>>& items) {
    std::vector<std::unique_ptr<string>> unique_items(items.size());
    for (size_t i = 0; i < items.size(); ++i) {
        unique_items[i].reset(new string(*items[i].get()));
    }

    return unique_items;
}

std::vector<std::shared_ptr<string>> DeDuplicate(
    const std::vector<std::unique_ptr<string>>& items) {
    std::vector<std::shared_ptr<string>> shared_items(items.size());
    std::map<string, std::shared_ptr<string>> map_items;
    for (size_t i = 0; i < items.size(); ++i) {
        string item = *items[i].get();
        if (map_items[item] == nullptr) {
            map_items[item].reset(new string(item));
        }
        shared_items[i] = map_items[item];
    }

    return shared_items;
}
