#pragma once

#include <iostream>
#include <vector>
template <typename T, typename P, typename F>
void TransformIf(T begin, T end, P p, F f) {
    T iter = begin;
    std::vector<std::pair<T, std::decay_t<decltype(std::declval<T>().operator*())>>> mas;
    while (iter != end) {
        try {
            if (p(*iter)) {
                try {
                    try {
                        mas.push_back({iter, *iter});
                    } catch (...) {
                    }
                    f(*iter);
                } catch (...) {
                    try {
                        for (auto i : mas) {
                            *i.first = i.second;
                        }
                    } catch (...) {
                        throw;
                    }
                    throw;
                }
            }
        } catch (...) {
            // std::cout << "exep\n";
            try {
                for (auto i : mas) {
                    // std::cout << i.second << '\n';
                    *i.first = i.second;
                }
            } catch (...) {
                throw;
            }
            throw;
        }
        ++iter;
    }
}
