#pragma once

#include <type_traits>
#include <utility>
#include <functional>

template <typename Signature>
class FunctionRef;

template <typename Signature, typename... Args>
class FunctionRef<Signature(Args...)> {
public:
    template <typename Func>
    FunctionRef(Func&& func) {
        func_ = reinterpret_cast<void*>(&func);

        using T = typename std::add_pointer_t<Func>;
        jump_ = [](void* function, Args&&... args) -> Signature {
            if constexpr (std::is_void_v<Signature>) {
                (*reinterpret_cast<T>(function))(std::forward<Args>(args)...);
            } else {
                return (*reinterpret_cast<T>(function))(std::forward<Args>(args)...);
            }
        };
    }

    Signature operator()(Args&&... args) {
        if constexpr (std::is_void_v<Signature>) {
            jump_(func_, std::forward<Args>(args)...);
        } else {
            return jump_(func_, std::forward<Args>(args)...);
        }
    }

private:
    void* func_;
    Signature (*jump_)(void* func, Args&&...);
};
