#pragma once

#include <condition_variable>
#include <mutex>
#include <stdexcept>
#include <utility>
#include <optional>

template <class T>
class UnbufferedChannel {
public:
    void Send(const T& value) {
        std::unique_lock<std::mutex> lock(mtx_send_);
        cv_send_.wait(lock, [this]() { return is_closed_ || !is_send_; });
        if (is_closed_) {
            throw std::runtime_error("rnb");
        }
        val_ = value;
        is_send_.exchange(true);
        cv_recv_.notify_one();
        cv_send_.wait(lock, [this]() { return is_closed_ || !is_send_; });
    }

    std::optional<T> Recv() {
        std::unique_lock<std::mutex> lock(mtx_recv_);
        cv_recv_.wait(lock, [this]() { return is_closed_ || is_send_; });
        if (!is_send_) {
            return std::nullopt;
        }
        auto val = val_.value();
        val_.reset();
        is_send_ = false;
        cv_send_.notify_one();
        return val;
    }

    void Close() {
        {
            std::lock_guard<std::mutex> lock_send(mtx_send_);
            std::lock_guard<std::mutex> lock_recv(mtx_recv_);
            is_closed_ = true;
            cv_send_.notify_all();
            cv_recv_.notify_all();
        }
    }

private:
    std::mutex mtx_send_;
    std::mutex mtx_recv_;
    std::condition_variable cv_send_;
    std::condition_variable cv_recv_;
    std::optional<T> val_;
    std::atomic<bool> is_send_ = false;
    bool is_closed_ = false;
};
