#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <omp.h>


unsigned long long solve(int row, int n, uint32_t columns, uint32_t diag1, uint32_t diag2, uint32_t mask) {
    if (row == n) {
        return 1ULL;
    }

    unsigned long long count = 0;
    uint32_t available = ~(columns | diag1 | diag2) & mask;

    while (available) {
        uint32_t pos = available & -available;   // rightmost available bit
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
    int n, threads;
    uint32_t mask;
    unsigned long long total = 0ULL;

    if (argc != 3) {
        printf("Usage: %s N threads\n", argv[0]);
        return 1;
    }

    n = atoi(argv[1]);
    threads = atoi(argv[2]);

    if (n < 1 || n > 15) {
        printf("N must be between 1 and 15\n");
        return 1;
    }

    if (threads < 1) {
        printf("threads must be at least 1\n");
        return 1;
    }

    omp_set_num_threads(threads);

    mask = (1u << n) - 1u;

    #pragma omp parallel for reduction(+:total) schedule(dynamic)
    for (int col = 0; col < n; col++) {
        uint32_t pos = 1u << col;

        total += solve(1, n,
        pos,
        (pos << 1) & mask,
        pos >> 1,
        mask);
    }

    printf("N=%d distinct solutions: %llu\n", n, total);

    return 0;
}