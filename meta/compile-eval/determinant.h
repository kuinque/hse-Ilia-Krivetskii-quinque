#pragma once

#include <array>

template <typename T>
constexpr bool CheckRow(int col, T first_row) {
    if (col == first_row) {
        return true;
    } else {
        return false;
    }
}

template <typename T, T... ints>
constexpr bool CheckRow(int col, std::integer_sequence<T, ints...> int_seq) {
    if (col == first_row) {
        return true;
    } else {
        return CheckRow(col, other_rows...);
    }
}

template <int N, typename... Args>
constexpr int find_determinant(const std::array<std::array<int, N>, N>& a, int cnt, Args... args) {
    if (cnt == N) {
        return 1;
    } else {
        int res = 0;
        int sign = 1;
        for (int k = 0; k < N; ++k) {
            if (!cnt && CheckRow(k, args...)) {
                continue;
            }

            res += sign * a[cnt][k] * find_determinant<N>(a, cnt + 1, args..., k);
            sign *= -1;
        }
        return res;
    }
}

template <int N>
constexpr int determinant(const std::array<std::array<int, N>, N>& a) {
    return find_determinant<N>(a, 0);
}
