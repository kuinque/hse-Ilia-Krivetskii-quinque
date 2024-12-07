#pragma once
#include <condition_variable>
#include <mutex>

class RWLock {
public:
    template <class Func>
    void Read(Func func) {
        read_.lock();
        ++blocked_readers_;
        if (blocked_readers_ == 1) {
            global_.lock();
        }
        read_.unlock();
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
        std::unique_lock<std::mutex> lock(global_);
        cond_var_.wait(lock, [this](){
            return blocked_readers_ == 0;
        });
        func();
        lock.unlock();
        cond_var_.notify_one();
    }

private:
    std::mutex read_;
    std::mutex global_;
    std::condition_variable cond_var_;
    int blocked_readers_ = 0;

    void EndRead() {
        read_.lock();
        --blocked_readers_;
        if (!blocked_readers_) {
            global_.unlock();
        }
        read_.unlock();
        cond_var_.notify_one();


    }
};
