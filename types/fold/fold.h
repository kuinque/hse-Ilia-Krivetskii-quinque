#pragma once

#include <type_traits>
#include <vector>
struct Sum {
    template <typename T>
    void operator()(T& t1, const T& t2) const {
        t1 += t2;
    }
};

struct Prod {
    template <typename T>
    void operator()(T& t1, const T& t2) const {
        t1 *= t2;
    }
};

struct Concat {
    template <typename T>
    void operator()(std::vector<T>& t1, const std::vector<T>& t2) const {
        t1.insert(t1.end(), t2.begin(), t2.end());
    }
};

template <class Iterator, class T, class BinaryOp>
T Fold(Iterator first, Iterator last, T init, BinaryOp func) {
    T ans = init;
    for (auto it = first; it != last; ++it) {
        func(ans, *it);
    }
    return ans;
}

class Length {
public:
    Length(int* length) : length_(length) {
    }
    template <typename T>
    void operator()(T& t1, const T& t2) {
        t1 += t2;
        ++(*length_);
    }

private:
    int* length_;
};
