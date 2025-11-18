#pragma once

constexpr bool is_prime(int x) {
    if (x < 2) {
        return false;
    } else {
        for (int i = 2; i * i <= x; ++i) {
            if (x % i == 0) {
                return false;
            }
        }
        return true;
    }
}

constexpr int next_prime(int x) {
    return is_prime(x) ? x : next_prime(x + 1);
}
