#pragma once

#include <constexpr_map.h>

#include <algorithm>
#include <type_traits>

template<class K, class V, int S>
constexpr auto Sort(ConstexprMap<K, V, S> map) {
    auto comparator = [](const std::pair<K, V>& lhs, const std::pair<K, V>& rhs) {
        if constexpr (std::is_integral_v<K>) {
            return lhs.first > rhs.first; 
        } else {
            return lhs.first < rhs.first;  
        }
    };
    std::sort(map.data_, map.data_ + map.size_, comparator);
    return map;
}
