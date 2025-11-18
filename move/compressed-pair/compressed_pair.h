#pragma once

#include <tuple>
#include <type_traits>
#include <utility>

struct FirstTag {};
struct SecondTag {};

template <typename T, typename Tag, bool IsEmpty = std::is_empty<T>::value && !std::is_final_v<T>>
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

template <typename T, typename Tag>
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
class CompressedPair : private Wrapper<F, FirstTag>, private Wrapper<S, SecondTag> {
public:
    CompressedPair() : Wrapper<F, FirstTag>(), Wrapper<S, SecondTag>() {
    }

    template <typename U, typename V,
              typename = std::enable_if_t<std::is_constructible_v<F, U&&> &&
                                          std::is_constructible_v<S, V&&>>>
    CompressedPair(U&& first, V&& second)
        : Wrapper<F, FirstTag>(std::forward<U>(first)),
          Wrapper<S, SecondTag>(std::forward<V>(second)) {
    }

    F& GetFirst() {
        return Wrapper<F, FirstTag>::Get();
    }

    const F& GetFirst() const {
        return Wrapper<F, FirstTag>::Get();
    }

    S& GetSecond() {
        return Wrapper<S, SecondTag>::Get();
    }

    const S& GetSecond() const {
        return Wrapper<S, SecondTag>::Get();
    }
};
