#pragma once

#include <exception>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <cstring>

class BaseTry {
public:
    BaseTry() : ex_(nullptr) {
    }
    template <typename E, typename = std::enable_if_t<std::is_base_of_v<std::exception, E>>>
    BaseTry(E&& ex) : ex_(std::make_exception_ptr(std::forward<E>(ex))) {
        try {
            throw ex;
        } catch (...) {
            ex_ = std::current_exception();
        }
    }
    BaseTry(std::exception_ptr ex) : ex_(ex) {
    }
    void Throw() {
        if (!ex_) {
            throw std::runtime_error("No exception");
        }
        std::rethrow_exception(ex_);
    }
    bool IsFailed() const {
        if (!ex_) {
            return false;
        }
        return true;
    }

    std::exception_ptr ex_;
};

template <class T>
class Try : private BaseTry {
public:
    Try() : BaseTry(), val_() {
    }
    Try(T val) : BaseTry(), val_(val) {
    }
    template <typename E, typename = std::enable_if_t<std::is_base_of_v<std::exception, E>>>
    explicit Try(E&& ex) : BaseTry(std::forward<E>(ex)), val_() {
    }
    explicit Try(std::exception_ptr ex) : BaseTry(ex), val_() {
    }
    const T& Value() const {
        if (ex_) {
            std::rethrow_exception(ex_);
        }
        if (val_ == T()) {
            throw std::runtime_error("Object is empty");
        }
        return val_;
    }
    void Throw() {
        ::BaseTry::Throw();
    }
    bool IsFailed() const {
        return ::BaseTry::IsFailed();
    }

private:
    T val_;
};

template <>
class Try<void> : private BaseTry {
public:
    Try() : BaseTry() {
    }
    template <typename E, typename = std::enable_if_t<std::is_base_of_v<std::exception, E>>>
    explicit Try(E&& ex) : BaseTry(std::forward<E>(ex)) {
    }
    explicit Try(std::exception_ptr ex) : BaseTry(ex) {
    }
    void Throw() {
        ::BaseTry::Throw();
    }
    bool IsFailed() const {
        return ::BaseTry::IsFailed();
    }
};

// template <typename F, typename... Args>
// concept IsVoidFunction = requires(F f, Args... args) {
//     { f(std::declval<Args>()...) } -> std::same_as<void>;
// };

template <class Function, class... Args>
auto TryRun(Function func, Args... args) {
    using ReturnType = decltype(func(args...));
    try {
        if constexpr (std::is_same_v<ReturnType, void>) {
            func(std::forward<Args>(args)...);
            return Try<ReturnType>();
        } else if constexpr (!std::is_same_v<ReturnType, void>) {
            return Try<ReturnType>(func(std::forward<Args>(args)...));
        }

    } catch (const std::exception& e) {
        return Try<ReturnType>(std::current_exception());
    } catch (const char* msg) {
        return Try<ReturnType>(std::runtime_error(msg));
    } catch (int code) {
        return Try<ReturnType>(std::runtime_error(std::strerror(code)));
    } catch (...) {
        return Try<ReturnType>(std::runtime_error("Unknown exception"));
    }
}
