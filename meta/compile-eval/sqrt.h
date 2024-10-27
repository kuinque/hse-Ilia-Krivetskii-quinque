template<bool Condition, typename A, typename B>
struct Conditional {};

// Специализация для истинного условия
template<typename A, typename B>
struct Conditional<true, A, B> {
    typedef A Type;
};

// Специализация для ложного условия
template<typename A, typename B>
struct Conditional<false, A, B> {
    typedef B Type;
};

template <int L, int R, int N>
struct SqrtCalc {
    static const int kMid = (L + R) / 2;
    typedef typename Conditional<(1LL * kMid * kMid >= N),
        SqrtCalc<L, kMid, N>,
        SqrtCalc<kMid + 1, R, N> >::Type Next;
    enum { value = Next::value };
};

template <int M, int N>
struct SqrtCalc<M, M, N> {
    enum { value = M };
};

template <int N>
struct Sqrt {
    enum { value = SqrtCalc<0, N / 2 + 1, N>::value };
};
