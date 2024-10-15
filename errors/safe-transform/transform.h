#pragma once

#include <iostream>
#include <vector>
template <typename T, typename P, typename F>
void TransformIf(T begin, T end, P p, F f) {
    T iter = begin;
    // std::cout << "penis\n";
    std::vector<std::pair<T, std::decay_t<decltype(std::declval<T>().operator*())>>> mas;
    while (iter != end) {
        T tmp = iter;
        for (int i = 0; tmp != end && i < 100; ++i) {
            try {
                p(*tmp);
            } catch (...) {
                try {
                    for (auto &i : mas) {
                        *i.first = i.second;
                    }
                } catch (...) {
                    throw;
                }
                throw;
            }
            ++tmp;
        }
        for (int i = 0; iter != end && i < 100; ++i) {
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
                try {
                    for (auto &i : mas) {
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
}
