#pragma once

#include <memory>
#include <utility>

template <typename T>
void NoOp() {
}

typedef void (*TVoidFunction)();

class Any {
public:
    Any() : ptr_(nullptr) {
    }

    template <class T>
    Any(const T& value) : ptr_(new AnyTypeInit(value)) {
    }

    template <class T>
    Any& operator=(const T& value) {
        Any rhs = Any(value);
        Swap(rhs);
        return *this;
    }

    Any(const Any& rhs) : ptr_(rhs.ptr_ == nullptr ? nullptr : rhs.ptr_->Clone()) {
    }
    Any& operator=(const Any& rhs) {
        Any tmp = Any(rhs);
        Swap(tmp);
        return *this;
    }
    ~Any() {
    }

    bool Empty() const {
        return ptr_ == nullptr;
    }

    void Clear() {
        ptr_ = nullptr;
    }
    void Swap(Any& rhs) {
        std::swap(ptr_, rhs.ptr_);
    }

    template <typename T>
    const T& GetValue() const {
        if (ptr_ == nullptr || ptr_->GetTag() != &NoOp<T>) {
            throw std::bad_cast();
        }
        try {

            return static_cast<AnyTypeInit<T>&>(*ptr_).val_;
        } catch (...) {
            throw std::bad_cast();
        }
    }

private:
    class AnyType {
    public:
        virtual ~AnyType() = default;
        virtual TVoidFunction GetTag() = 0;
        virtual std::unique_ptr<AnyType> Clone() const = 0;
    };

    template <class T>
    class AnyTypeInit : public AnyType {
    public:
        AnyTypeInit(const T& val) : val_(val) {
        }
        TVoidFunction GetTag() override {
            return &NoOp<T>;
        }
        std::unique_ptr<AnyType> Clone() const override {
            return std::make_unique<AnyTypeInit>(*this);
        }

        T val_;
    };

    std::unique_ptr<AnyType> ptr_;
};
