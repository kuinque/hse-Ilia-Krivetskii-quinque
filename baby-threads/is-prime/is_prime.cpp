#include "is_prime.h"
#include <cmath>
#include <algorithm>
#include <thread>
#include <atomic>
#include <vector>

bool IsPrime(uint64_t x) {
    if (x <= 1) {
        return false;
    }
    uint64_t root = sqrt(x);

    unsigned int num_cores = std::thread::hardware_concurrency();
    std::vector<std::thread> threads;
    std::atomic<bool> flag(false);

    for (uint t = 0; t < num_cores; ++t) {
        threads.emplace_back([t, x, root, num_cores, &flag]() {
            for (auto i = 2ull + t; i <= root; i += num_cores) {
                if (flag.load()) {
                    return;
                }
                if (x % i == 0) {
                    flag.store(true);
                    return;
                }
            }
        });
    }

    for (auto &t : threads) {
        t.join();
    }

    return !flag.load();
}
