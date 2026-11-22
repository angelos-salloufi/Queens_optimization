#include <iostream>
#include <cstdlib>
#include <cstdint>
#include <functional>
#include <oneapi/tbb/blocked_range.h>
#include <oneapi/tbb/parallel_reduce.h>
#include <oneapi/tbb/global_control.h>

namespace tbb = oneapi::tbb;
using ull = unsigned long long;

ull solve(int row, int n, uint32_t columns, uint32_t diag1, uint32_t diag2, uint32_t mask) {
    if (row == n) {
        return 1ULL;
    }

    ull count = 0;
    uint32_t available = ~(columns | diag1 | diag2) & mask;

    while (available) {
        uint32_t pos = available & -available;
        available -= pos;

        count += solve(row + 1, n,
        columns | pos,
        ((diag1 | pos) << 1) & mask,
        (diag2 | pos) >> 1,
        mask);
    }

    return count;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        std::cout << "Usage: " << argv[0] << " N THREADS\n";
        return 1;
    }

    int n = std::atoi(argv[1]);
    int threads = std::atoi(argv[2]);

    if (n < 1 || n > 15) {
        std::cout << "N must be between 1 and 15\n";
        return 1;
    }

    if (threads < 1) {
        std::cout << "THREADS must be at least 1\n";
        return 1;
    }

    tbb::global_control control(tbb::global_control::max_allowed_parallelism, threads);

    uint32_t mask = (1u << n) - 1u;

    ull total = tbb::parallel_reduce(
        tbb::blocked_range<int>(0, n),
        0ULL,
        [&](const tbb::blocked_range<int>& r, ull local_sum) -> ull {
            for (int col = r.begin(); col != r.end(); ++col) {
                uint32_t pos = 1u << col;

                local_sum += solve(1, n,
                pos,
                (pos << 1) & mask,
                pos >> 1,
                mask);
            }
            return local_sum;
        },
        std::plus<ull>()
    );

    std::cout << "N=" << n << " distinct solutions: " << total << "\n";
    return 0;
}
