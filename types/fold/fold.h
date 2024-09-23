#pragma once

#include <type_traits>
#include <vector>
struct Sum {
    template <typename T>
    T operator()(T t1, T t2) const {
        return t1 + t2;
    }
};

struct Prod {
    template <typename T>
    T operator()(T t1, T t2) const {
        return t1 * t2;
    }
};

struct Concat {
    template <typename T>
    std::vector<T>& operator()(std::vector<T> t1, std::vector<T> t2) const {
        t1.insert(t1.end(), t2.begin(), t2.end());
        return t1;
    }
};

template <class Iterator, class T, class BinaryOp>
T Fold(Iterator first, Iterator last, T init, BinaryOp func) {
    T ans = init;
    for (auto it = first; it != last; ++it) {
        ans = func(ans, *it);
    }
    return ans;
}

class Length {
public:
    Length(int* length) : length_(length) {
    }
    template <typename T>
    T& operator()(T& t1, T& t2) {
        ++(*length_);
        return t1 + t2;
    }

private:
    int* length_;
};
