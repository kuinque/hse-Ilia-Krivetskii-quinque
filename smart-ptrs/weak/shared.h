#pragma once

#include "sw_fwd.h"  // Forward declaration

#include <cstddef>  // std::nullptr_t
#include <iostream>
#include <memory>
#include <utility>

// https://en.cppreference.com/w/cpp/memory/shared_ptr
class SharedCounter {
public:
    SharedCounter() : shared_counter_(1) {
    }
    virtual ~SharedCounter() {
    }

    void SharedInc() noexcept {
        ++shared_counter_;
    }

    void SharedDec() noexcept {
        --shared_counter_;
    }

    long SharedCount() const noexcept {
        return shared_counter_;
    }

    bool IsZero() const noexcept {
        return shared_counter_ == 0;
    }

private:
    long shared_counter_;
};

class BaseControlBlock : public SharedCounter {
public:
    BaseControlBlock() : weak_counter_() {
    }
    virtual ~BaseControlBlock() {
    }

    void WeakInc() noexcept {
        ++weak_counter_;
    }
    void WeakDec() noexcept {
        --weak_counter_;
    }
    long WeakCount() const noexcept {
        return weak_counter_;
    }
    BaseControlBlock* Lock() {
        return (SharedCounter::IsZero() ? nullptr : this);
    }
    bool IsEmpty() const noexcept {
        return SharedCounter::IsZero() && weak_counter_ == 0;
    }
    long UseCount() const noexcept {
        return SharedCount();
    }
    virtual void OnZero() = 0;
    virtual void DeleteBlock() = 0;

private:
    long weak_counter_;
};

template <typename T>
class ControlBlockTwo : public BaseControlBlock {
public:
    ControlBlockTwo(T* data) : BaseControlBlock(), data_(data) {
    }
    ~ControlBlockTwo() {
    }
    T* Get() {
        return data_;
    }
    void OnZero() override {
        delete data_;
    }
    void DeleteBlock() override {
        delete this;
    }

    T* data_;
};

template <typename T>
class ControlBlockOne : public BaseControlBlock {
public:
    template <typename... Args>
    ControlBlockOne(Args&&... args) : BaseControlBlock(), data_(std::forward<Args>(args)...) {
    }
    ~ControlBlockOne() {
    }
    T* Get() {
        return &data_;
    }
    void OnZero() override {
        data_.~T();
    }
    void DeleteBlock() override {
        delete reinterpret_cast<
            std::aligned_storage_t<sizeof(ControlBlockOne<T>), alignof(ControlBlockOne<T>)>*>(this);
    }

private:
    T data_;
};

template <typename T>
class SharedPtr {
public:
    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    SharedPtr() noexcept : control_block_(nullptr), ptr_(nullptr) {
    }
    SharedPtr(std::nullptr_t) noexcept : control_block_(nullptr), ptr_(nullptr) {
    }
    template <class Y, class = std::__enable_if_t<std::is_convertible_v<Y*, T*>>>
    explicit SharedPtr(Y* ptr) : control_block_(new ControlBlockTwo<Y>(ptr)), ptr_(ptr) {
    }

    SharedPtr(const SharedPtr& other) noexcept
        : control_block_(other.control_block_), ptr_(other.ptr_) {
        if (control_block_) {
            control_block_->SharedInc();
        }
    }
    SharedPtr(SharedPtr&& other) noexcept : control_block_(other.control_block_), ptr_(other.ptr_) {
        other.control_block_ = nullptr;
        other.ptr_ = nullptr;
    }
    template <class Y, class = std::__enable_if_t<std::is_convertible_v<Y*, T*>>>
    SharedPtr<Y>(const SharedPtr<Y>& other)
        : control_block_(other.control_block_), ptr_(other.ptr_) {
        if (control_block_) {
            control_block_->SharedInc();
        }
    }
    template <class Y, class = std::__enable_if_t<std::is_convertible_v<Y*, T*>>>
    SharedPtr<Y>(SharedPtr<Y>&& other) : control_block_(other.control_block_), ptr_(other.ptr_) {
        other.control_block_ = nullptr;
        other.ptr_ = nullptr;
    }

    SharedPtr(BaseControlBlock* control_block, T* ptr) : control_block_(control_block), ptr_(ptr) {
    }

    // Aliasing constructor
    // #8 from https://en.cppreference.com/w/cpp/memory/shared_ptr/shared_ptr
    template <typename Y>
    SharedPtr(const SharedPtr<Y>& other, T* ptr) noexcept
        : control_block_(other.control_block_), ptr_(ptr) {
        if (control_block_) {
            control_block_->SharedInc();
        }
    }

    // Promote `WeakPtr`
    // #11 from https://en.cppreference.com/w/cpp/memory/shared_ptr/shared_ptr
    explicit SharedPtr(const WeakPtr<T>& other)
        : control_block_(other.control_block_ ? other.control_block_->Lock() : nullptr),
          ptr_(other.ptr_) {
        if (control_block_ == nullptr) {
            throw BadWeakPtr();
        }
        control_block_->SharedInc();
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator=`-s

    SharedPtr& operator=(const SharedPtr& other) noexcept {
        SharedPtr(other).Swap(*this);
        return *this;
    }
    SharedPtr& operator=(SharedPtr&& other) {
        SharedPtr(std::move(other)).Swap(*this);
        other.control_block_ = nullptr;
        other.ptr_ = nullptr;
        return *this;
    }
    template <class Y, class = std::__enable_if_t<std::is_convertible_v<Y*, T*>>>
    SharedPtr& operator=(const SharedPtr<Y>& other) noexcept {
        SharedPtr<T>(other).Swap(*this);
        return *this;
    }
    template <class Y, class = std::__enable_if_t<std::is_convertible_v<Y*, T*>>>
    SharedPtr& operator=(SharedPtr<Y>&& other) {
        SharedPtr<T>(std::move(other)).Swap(*this);
        other.control_block_ = nullptr;
        other.ptr_ = nullptr;
        return *this;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Destructor

    ~SharedPtr() noexcept {
        std::cout << "shared_penis\n";
        if (control_block_) {
            control_block_->SharedDec();
            if (!control_block_->UseCount()) {
                control_block_->OnZero();
                if (!control_block_->WeakCount()) {
                    std::cout << "shared_hui\n";
                    control_block_->DeleteBlock();
                }
            }
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Modifiers

    void Reset() noexcept {
        SharedPtr().Swap(*this);
    }
    template <class Y>
    void Reset(Y* ptr) {
        SharedPtr(ptr).Swap(*this);
    }
    void Swap(SharedPtr& other) noexcept {
        std::swap(control_block_, other.control_block_);
        std::swap(ptr_, other.ptr_);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Observers

    T* Get() const {
        return ptr_;
    }
    T& operator*() const {
        return *ptr_;
    }
    T* operator->() const {
        return ptr_;
    }
    size_t UseCount() const {
        return control_block_ ? control_block_->UseCount() : 0;
    }
    explicit operator bool() const {
        return Get() != nullptr;
    }
    template <typename Y>
    friend class SharedPtr;
    template <typename Y>
    friend class WeakPtr;

private:
    BaseControlBlock* control_block_;
    T* ptr_;
};

template <typename T, typename U>
inline bool operator==(const SharedPtr<T>& left, const SharedPtr<U>& right) {
    return left.Get() == right.Get();
}

// Allocate memory only once
template <typename T, typename... Args>
SharedPtr<T> MakeShared(Args&&... args) {
    void* buffer =
        new std::aligned_storage_t<sizeof(ControlBlockOne<T>), alignof(ControlBlockOne<T>)>;
    try {
        ControlBlockOne<T>* tmp = new (buffer) ControlBlockOne<T>(std::forward<Args>(args)...);
        return SharedPtr<T>(tmp, tmp->Get());
    } catch (...) {
        delete static_cast<ControlBlockOne<T>*>(buffer);
        return SharedPtr<T>();
    }
}

// Look for usage examples in tests
template <typename T>
class EnableSharedFromThis {
public:
    SharedPtr<T> SharedFromThis();
    SharedPtr<const T> SharedFromThis() const;

    WeakPtr<T> WeakFromThis() noexcept;
    WeakPtr<const T> WeakFromThis() const noexcept;
};
