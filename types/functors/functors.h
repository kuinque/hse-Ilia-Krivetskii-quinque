#pragma once

#include <vector>

template <class Functor>
class ReverseBinaryFunctor {
public:
    ReverseBinaryFunctor(const Functor& func) : functor_(func) {
    }

    template <typename T>
    bool operator()(T t1, T t2) {
        return !functor_(t1, t2);
    }

private:
    Functor functor_;
};

template <class Functor>
class ReverseUnaryFunctor {
public:
    ReverseUnaryFunctor(const Functor& func) : functor_(func) {
    }

    template <typename T>
    bool operator()(T t) {
        return !functor_(t);
    }

private:
    Functor functor_;
};

template <class Functor>
ReverseUnaryFunctor<Functor> MakeReverseUnaryFunctor(Functor functor) {
    return ReverseUnaryFunctor<Functor>(functor);
}

template <class Functor>
ReverseBinaryFunctor<Functor> MakeReverseBinaryFunctor(Functor functor) {
    return ReverseBinaryFunctor<Functor>(functor);
}
