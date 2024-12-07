#pragma once
#include <condition_variable>
#include <mutex>

class RWLock {
public:
    template <class Func>
    void Read(Func func) {
        {
            std::lock_guard<std::mutex> lock(global_);
            ++blocked_readers_;
        }
        try {
            func();
        } catch (...) {
            EndRead();
            throw;
        }
        EndRead();
    }

    template <class Func>
    void Write(Func func) {
        {
            std::unique_lock<std::mutex> lock(global_);
            cond_var_.wait(lock, [this]() { return blocked_readers_ == 0; });
            func();
            lock.unlock();
        }
        cond_var_.notify_one();
    }

private:
    std::mutex global_;
    std::condition_variable cond_var_;
    int blocked_readers_ = 0;

    void EndRead() {
        {
            {
                std::lock_guard<std::mutex> lock(global_);
                --blocked_readers_;
            }
            cond_var_.notify_one();
        }
    }
};
