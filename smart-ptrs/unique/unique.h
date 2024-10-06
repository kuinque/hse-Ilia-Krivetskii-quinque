#pragma once

#include "compressed_pair.h"

#include <cstddef>  // std::nullptr_t
#include <type_traits>
#include <utility>

template <typename T>
struct Slug {
    Slug() = default;
    template <class V, std::enable_if_t<std::is_convertible<V*, T*>::value, int> = 0>
    Slug(const Slug<V>&) {
    }
    void operator()(T* ptr) const noexcept {
        delete ptr;
    }
};

// Primary template
template <typename T, typename Deleter = Slug<T>>
class UniquePtr {
public:
    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    explicit UniquePtr(T* ptr = nullptr) noexcept : ptr_(ptr, Deleter{}) {
    }

    template <class V>
    UniquePtr(V* ptr, Deleter deleter) noexcept : ptr_(ptr, deleter) {
    }

    UniquePtr(const UniquePtr& other) = delete;

    UniquePtr(UniquePtr&& other) noexcept : ptr_(other.Release(), other.GetDeleter()) {
    }

    template <class U, class Del>
    UniquePtr(const UniquePtr<U, Del>& other) = delete;

    template <class U, class Del>
    UniquePtr(UniquePtr<U, Del>&& other) noexcept : ptr_(other.Release(), other.GetDeleter()) {
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator=`-s

    UniquePtr& operator=(const UniquePtr& other) = delete;
    UniquePtr& operator=(UniquePtr&& other) noexcept {
        if (&other == this) {
            return *this;
        }
        Reset(other.Release());
        ptr_.GetSecond() = std::forward<Deleter>(other.GetDeleter());
        return *this;
    }
    template <class U, class Del>
    UniquePtr& operator=(const UniquePtr<U, Del>& other) = delete;
    template <class U, class Del>
    UniquePtr& operator=(UniquePtr<U, Del>&& other) noexcept {
        Reset(other.Release());
        ptr_.GetSecond() = std::forward<Del>(other.GetDeleter());
        return *this;
    }
    UniquePtr& operator=(std::nullptr_t) noexcept {
        Reset();
        return *this;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Destructor

    ~UniquePtr() {
        Reset();
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Modifiers

    T* Release() noexcept {
        T* tmp = ptr_.GetFirst();
        ptr_.GetFirst() = nullptr;
        return tmp;
    }
    void Reset(T* ptr = nullptr) {
        T* tmp = ptr_.GetFirst();
        ptr_.GetFirst() = ptr;
        if (tmp) {
            ptr_.GetSecond()(tmp);
        }
    }
    void Swap(UniquePtr& other) noexcept {
        std::swap(ptr_.GetFirst(), other.ptr_.GetFirst());
        std::swap(ptr_.GetSecond(), other.ptr_.GetSecond());
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Observers

    T* Get() const noexcept {
        return ptr_.GetFirst();
    }
    Deleter& GetDeleter() noexcept {
        return ptr_.GetSecond();
    }
    const Deleter& GetDeleter() const noexcept {
        return ptr_.GetSecond();
    }
    explicit operator bool() const noexcept {
        return ptr_.GetFirst() != nullptr;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Single-object dereference operators

    template <typename U = T, std::enable_if_t<!std::is_void_v<U>, int> = 0>
    U& operator*() const {
        return *ptr_.GetFirst();
    }
    template <typename U = T, std::enable_if_t<!std::is_void_v<U>, int> = 0>
    U* operator->() const {
        return ptr_.GetFirst();
    }

private:
    CompressedPair<T*, Deleter> ptr_;
};

template <typename T>
struct Slug<T[]> {
    Slug() = default;
    template <class V, std::enable_if_t<std::is_convertible<V*, T*>::value, int> = 0>
    Slug(const Slug<V>&) {
    }
    void operator()(T* ptr) const noexcept {
        delete[] ptr;
    }
};


template <typename T, typename Deleter>
class UniquePtr<T[], Deleter> {
public:
    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    explicit UniquePtr(T* ptr = nullptr) noexcept : ptr_(ptr, Deleter{}) {
    }

    template <class V>
    UniquePtr(V* ptr, Deleter deleter) noexcept : ptr_(ptr, deleter) {
    }

    UniquePtr(const UniquePtr& other) = delete;

    UniquePtr(UniquePtr&& other) noexcept : ptr_(other.Release(), other.GetDeleter()) {
    }

    template <class U, class Del>
    UniquePtr(const UniquePtr<U, Del>& other) = delete;

    template <class U, class Del>
    UniquePtr(UniquePtr<U, Del>&& other) noexcept : ptr_(other.Release(), other.GetDeleter()) {
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator=`-s

    UniquePtr& operator=(const UniquePtr& other) = delete;
    UniquePtr& operator=(UniquePtr&& other) noexcept {
        if (&other == this) {
            return *this;
        }
        Reset(other.Release());
        ptr_.GetSecond() = std::forward<Deleter>(other.GetDeleter());
        return *this;
    }
    template <class U, class Del>
    UniquePtr& operator=(const UniquePtr<U, Del>& other) = delete;
    template <class U, class Del>
    UniquePtr& operator=(UniquePtr<U, Del>&& other) noexcept {
        Reset(other.Release());
        ptr_.GetSecond() = std::forward<Del>(other.GetDeleter());
        return *this;
    }
    UniquePtr& operator=(std::nullptr_t) noexcept {
        Reset();
        return *this;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Destructor

    ~UniquePtr() {
        Reset();
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Modifiers

    T* Release() noexcept {
        T* tmp = ptr_.GetFirst();
        ptr_.GetFirst() = nullptr;
        return tmp;
    }
    void Reset(T* ptr = nullptr) {
        T* tmp = ptr_.GetFirst();
        ptr_.GetFirst() = ptr;
        if (tmp) {
            ptr_.GetSecond()(tmp);
        }
    }
    void Swap(UniquePtr& other) noexcept {
        std::swap(ptr_.GetFirst(), other.ptr_.GetFirst());
        std::swap(ptr_.GetSecond(), other.ptr_.GetSecond());
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Observers

    T* Get() const noexcept {
        return ptr_.GetFirst();
    }
    Deleter& GetDeleter() noexcept {
        return ptr_.GetSecond();
    }
    const Deleter& GetDeleter() const noexcept {
        return ptr_.GetSecond();
    }
    explicit operator bool() const noexcept {
        return ptr_.GetFirst() != nullptr;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Single-object dereference operators

    template <typename U = T, std::enable_if_t<!std::is_void_v<U>, int> = 0>
    U operator[](size_t i) const {
        return ptr_.GetFirst()[i];
    }
    template <typename U = T, std::enable_if_t<!std::is_void_v<U>, int> = 0>
    U& operator[](size_t i) {
        return ptr_.GetFirst()[i];
    }

private:
    CompressedPair<T*, Deleter> ptr_;
};
