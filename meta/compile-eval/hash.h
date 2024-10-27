#pragma once

constexpr int powMod(int a, int b, int mod) {
    return (b == 0) ? 1 : (1ll * a * powMod(a, b - 1, mod)) % mod;
}

constexpr int hashCalc(const char* s, int p, int mod, int idx) {
    return (s[idx] == '\0')
               ? 0
               : (1ll * s[idx] * powMod(p, idx, mod) % mod + hashCalc(s, p, mod, idx + 1)) %
                     mod;
}

constexpr int hash(const char* s, int p, int mod) {
    return hashCalc(s, p, mod, 0);
}
