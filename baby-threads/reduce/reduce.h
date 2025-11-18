#pragma once
#include <algorithm>
#include <mutex>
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
    if (!num_threads) {
        num_threads = 1;
    }
    size_t chunk_sz = (sz + num_threads - 1) / num_threads;

    std::vector<T> thread_results(num_threads);
    std::vector<std::thread> threads;
    threads.reserve(num_threads);
    std::mutex mtx;

    for (size_t num_thread = 0; num_thread < num_threads; ++num_thread) {
        auto chunk_begin = first + (num_thread * chunk_sz);
        auto chunk_end = first + (std::min((num_thread + 1) * chunk_sz, sz));

        threads.emplace_back(
            [chunk_begin, chunk_end, &func, num_thread, &thread_results, &initial_value, &mtx] {
                auto it = chunk_begin;
                auto value = initial_value;
                while (it != chunk_end) {
                    value = func(value, *it);
                    ++it;
                }
                {
                    std::scoped_lock scp_mtx{mtx};
                    thread_results[num_thread] = value;
                }
            });
    }

    for (auto& thread : threads) {
        thread.join();
    }

    T result = thread_results[0];
    for (size_t i = 1; i < num_threads; ++i) {
        result = func(result, thread_results[i]);
    }

    return result;
}
