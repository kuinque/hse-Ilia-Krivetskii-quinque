#pragma once

#include <array>

template <const int N>
constexpr int Det(const std::array<std::array<int, N>, N>& matr, const int row, const int col,
                  const bool cols[N]) {
    if (row >= N && col >= N) {
        return 1;
    }
    int res = 0;
    int cnt = 0;
    bool new_cols[N];
    for (int i = 0; i < N; i++) {
        new_cols[i] = cols[i];
    }
    for (int i = 0; i < N; i++) {
        if (!cols[i]) {
            continue;
        }
        int tmp = matr[row][i];
        if (cnt % 2 != 0) {
            tmp *= -1;
        }
        cnt++;

        new_cols[i] = false;
        res += tmp * Det<N>(matr, row + 1, col + 1, new_cols);
        new_cols[i] = true;
    }
    return res;
}

template <const int N>
constexpr int determinant(const std::array<std::array<int, N>, N>& matr) {
    if (N == 1) {
        return matr[0][0];
    }
    bool columns[N];
    for (int i = 0; i < N; i++) {
        columns[i] = true;
    }
    return Det<N>(matr, 0, 0, columns);
}
