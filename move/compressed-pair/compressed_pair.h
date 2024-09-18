#pragma once

#include <tuple>
#include <type_traits>
#include <utility>

template <typename T, size_t Tag, bool IsEmpty = std::is_empty<T>::value && !std::is_final_v<T>>
class Wrapper {
public:
    Wrapper() : v_() {
    }

    template <typename S, typename = std::enable_if_t<std::is_constructible_v<T, S&&>>>
    Wrapper(S&& v) : v_(std::forward<S>(v)) {
    }

    T& Get() {
        return v_;
    }

    const T& Get() const {
        return v_;
    }

private:
    T v_;
};

template <typename T, size_t Tag>
class Wrapper<T, Tag, true> : private T {
public:
    Wrapper() : T() {
    }

    template <typename S, typename = std::enable_if_t<std::is_constructible_v<T, S&&>>>
    Wrapper(S&& v) : T(std::forward<S>(v)) {
    }

    T& Get() {
        return (*this);
    }

    const T& Get() const {
        return (*this);
    }
};

// Me think, why waste time write lot code, when few code do trick.
template <class F, class S>
class CompressedPair : private Wrapper<F, 0>, private Wrapper<S, 1> {
public:
    CompressedPair() : Wrapper<F, 0>(), Wrapper<S, 1>() {
    }

    template <typename U, typename V,
              typename = std::enable_if_t<std::is_constructible_v<F, U&&> &&
                                          std::is_constructible_v<S, V&&>>>
    CompressedPair(U&& first, V&& second)
        : Wrapper<F, 0>(std::forward<U>(first)), Wrapper<S, 1>(std::forward<V>(second)) {
    }

    F& GetFirst() {
        return Wrapper<F, 0>::Get();
    }

    const F& GetFirst() const {
        return Wrapper<F, 0>::Get();
    }

    S& GetSecond() {
        return Wrapper<S, 1>::Get();
    }

    const S& GetSecond() const {
        return Wrapper<S, 1>::Get();
    }
};
