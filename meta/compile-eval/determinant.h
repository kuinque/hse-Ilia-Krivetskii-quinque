#pragma once

#include <array>

constexpr bool CheckCol(int) {
    return false;
}

template <typename T>
constexpr bool CheckCol(int col, T first_col) {
    return col == first_col;
}

template <typename T, typename... Ints>
constexpr bool CheckCol(int col, T first_col, Ints... other_cols) {
    return col == first_col ? true : CheckCol(col, other_cols...);
}

template <int N, typename... Ints>
constexpr int find_determinant(const std::array<std::array<int, N>, N>& a, int cnt, Ints... cols) {
    return (cnt == N) ? 1 : [&]() {
        int res = 0;
        int sign = 1;
        for (int k = 0; k < N; ++k) {
            res += CheckCol(k, cols...)
                       ? 0
                       : sign * a[cnt][k] * find_determinant<N>(a, cnt + 1, cols..., k);

            sign *= CheckCol(k, cols...) ? 1 : -1;
        }
        return res;
    }();
}

template <int N>
constexpr int determinant(const std::array<std::array<int, N>, N>& a) {
    return find_determinant<N>(a, 0);
}
