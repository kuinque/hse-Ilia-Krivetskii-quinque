#pragma once

#include <iostream>
#include <utility>
#include "sw_fwd.h"  // Forward declaration
#include "shared.h"

// https://en.cppreference.com/w/cpp/memory/weak_ptr
template <typename T>
class WeakPtr {
public:
    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    WeakPtr() noexcept : control_block_(nullptr), ptr_(nullptr) {
    }

    WeakPtr(const WeakPtr& other) noexcept
        : control_block_(other.control_block_), ptr_(other.ptr_) {
        if (control_block_) {
            control_block_->WeakInc();
        }
    }
    WeakPtr(WeakPtr&& other) noexcept
        : control_block_(std::move(other.control_block_)), ptr_(other.ptr_) {
        other.control_block_ = nullptr;
        other.ptr_ = nullptr;
    }

    // Demote `SharedPtr`
    // #2 from https://en.cppreference.com/w/cpp/memory/weak_ptr/weak_ptr
    WeakPtr(const SharedPtr<T>& other) noexcept
        : control_block_(other.control_block_), ptr_(other.ptr_) {
        if (control_block_) {
            control_block_->WeakInc();
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator=`-s

    WeakPtr& operator=(const WeakPtr& other) noexcept {
        if (this != &other) {
            WeakPtr(other).Swap(*this);
        }
        return *this;
    }
    WeakPtr& operator=(WeakPtr&& other) {
        if (this != &other) {
            WeakPtr(std::move(other)).Swap(*this);
        }
        return *this;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Destructor

    ~WeakPtr() {
        std::cout << "penis\n";
        if (control_block_) {
            control_block_->WeakDec();
            if (!control_block_->UseCount() && !control_block_->WeakCount()) {
                std::cout << "hui\n";
                control_block_->DeleteBlock();
            }
            control_block_ = nullptr;
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Modifiers

    void Reset() noexcept {
        WeakPtr().Swap(*this);
    }
    void Swap(WeakPtr& other) noexcept {
        std::swap(control_block_, other.control_block_);
        std::swap(ptr_, other.ptr_);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Observers

    size_t UseCount() const noexcept {
        return control_block_ ? static_cast<size_t>(control_block_->UseCount()) : 0;
    }
    bool Expired() const noexcept {
        return control_block_ == nullptr || !control_block_->UseCount();
    }
    SharedPtr<T> Lock() const {
        SharedPtr<T> tmp;
        tmp.control_block_ = control_block_ ? control_block_->Lock() : nullptr;
        if (tmp.control_block_) {
            tmp.control_block_->SharedInc();
            tmp.ptr_ = ptr_;
        }
        return tmp;
    }
    template <typename Y>
    friend class SharedPtr;

private:
    BaseControlBlock* control_block_;
    T* ptr_;
};
