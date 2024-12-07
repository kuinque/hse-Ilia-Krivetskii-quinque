#pragma once

#include <condition_variable>
#include <mutex>
#include <queue>
#include <stdexcept>
#include <utility>
#include <optional>
#include <vector>

template <class T>
class BufferedChannel {
public:
    explicit BufferedChannel(int size) : size_(size), closed_(false) {
    }

    void Send(const T& value) {
        std::unique_lock<std::mutex> lock(mtx_);
        cv_send_.wait(lock, [this]() {
            return q_.size() < static_cast<size_t>(size_) || closed_;
        });
        if (closed_) {
            throw std::runtime_error("error");
        }
        q_.push(value);
        lock.unlock();
        cv_recv_.notify_one();
    }

    std::optional<T> Recv() {
        std::unique_lock<std::mutex> lock(mtx_);
        cv_recv_.wait(lock, [this]() { return !q_.empty() || closed_; });
        if (q_.empty()) {
            return std::nullopt;
        }
        auto ret = q_.front();
        q_.pop();
        cv_send_.notify_one();
        return ret;
    }

    void Close() {
        std::unique_lock<std::mutex> lock(mtx_);
        closed_ = true;
        cv_send_.notify_all();
        cv_recv_.notify_all();
    }

private:
    std::mutex mtx_;
    std::condition_variable cv_send_;
    std::condition_variable cv_recv_;
    int size_;
    std::queue<T> q_;
    bool closed_;
};
