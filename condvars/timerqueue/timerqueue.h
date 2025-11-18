#pragma once

#include <algorithm>
#include <iostream>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <map>
#include <utility>
#include <vector>

template <class T>
class TimerQueue {
public:
    using Clock = std::chrono::system_clock;
    using TimePoint = Clock::time_point;

public:
    void Add(const T& item, TimePoint at) {
        {
            std::lock_guard<std::mutex> lock(mtx_);
            q_.push_back(std::make_pair(item, at));
            cond_var_.notify_one();
        }
    }

    T Pop() {
        {
            std::unique_lock<std::mutex> lock(mtx_);
            while (true) {
                if (q_.empty()) {
                    cond_var_.wait(lock);
                }
                auto del = q_.end();
                TimePoint mn = TimePoint::max();
                for (auto it = q_.begin(); it != q_.end(); ++it) {
                    if (it->second < mn) {
                        mn = it->second;
                        del = it;
                    }
                }
                if (mn <= Clock::now()) {
                    T ret = del->first;
                    q_.erase(del);
                    return ret;
                }
                cond_var_.wait_until(lock, mn);
            }
        }
    }

private:
    std::vector<std::pair<T, TimePoint>> q_;
    std::condition_variable cond_var_;
    std::mutex mtx_;
};
