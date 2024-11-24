#pragma once
#include <algorithm>
#include <iostream>
#include <thread>
#include <vector>
#include <iterator>

template <class RandomAccessIterator, class T, class Func>
T Reduce(RandomAccessIterator first, RandomAccessIterator last, const T& initial_value, Func func) {
    size_t sz = std::distance(first, last);
    if (!sz) {
        return initial_value;
    }
    size_t num_threads = std::min(sz, static_cast<size_t>(std::thread::hardware_concurrency()));
    size_t chunk_sz = sz / static_cast<size_t>(num_threads);
    ++num_threads;
    std::vector<T> thread_results(num_threads);
    std::vector<std::thread> threads;

    for (size_t num_thread = 0; num_thread < num_threads; ++num_thread) {
        auto chunk_begin = first + std::min(num_thread * chunk_sz, sz);
        threads.emplace_back(
            [chunk_begin, chunk_sz, last, &func, num_thread, &thread_results, &initial_value] {
                auto it = chunk_begin;
                auto value = initial_value;
                for (size_t i = 0; i < chunk_sz; ++i) {
                    if (it == last) {
                        break;
                    }
                    value = func(value, *it);
                    it++;
                }
                thread_results[num_thread] = value;
            });
    }

    auto result = initial_value;
    for (size_t num_thread = 0; num_thread < num_threads; ++num_thread) {
        threads[num_thread].join();
        result = func(result, thread_results[num_thread]);
    }

    return result;
}
