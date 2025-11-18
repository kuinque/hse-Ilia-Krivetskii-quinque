#pragma once

#include <memory>
#include <type_traits>
#include <utility>
template <typename Callback>
class CallbackStorage {
public:
    CallbackStorage(Callback&& callback) : is_deleted_(0) {
        ::new (GetCallbackBuffer()) Callback(std::move(callback));
    }
    void* GetCallbackBuffer() {
        return static_cast<void*>(callback_buffer_);
    }
    Callback& GetCallback() {
        return *reinterpret_cast<Callback*>(GetCallbackBuffer());
    }
    void Cancel() {
        if (is_deleted_) {
            return;
        }
        is_deleted_ = true;
        GetCallback().~Callback();
    }
    void Call() {
        if (!is_deleted_) {
            Callback& tmp = GetCallback();
            std::move(tmp)();
        }
    }
    ~CallbackStorage() {
        Cancel();
    }

private:
    alignas(Callback) char callback_buffer_[sizeof(Callback)];
    bool is_deleted_;
};

template <typename Callback>
class Defer final {
public:
    Defer(Callback&& callback) : callback_storage_(new CallbackStorage(std::move(callback))) {
    }
    void Invoke() && {
        callback_storage_->Call();
        callback_storage_->Cancel();
    }
    void Cancel() {
        callback_storage_->Cancel();
    }
    ~Defer() {
        callback_storage_->Call();
    }

private:
    std::unique_ptr<CallbackStorage<Callback>> callback_storage_;
};
