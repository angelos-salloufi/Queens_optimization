#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

typedef struct {
    int n;
    uint32_t mask;           // (1<<n)-1
    uint32_t *first_moves;   // each is a single bit column placement for row 0
    int moves_count;

    int next_job;            // shared index
    pthread_mutex_t lock;

    uint64_t total;          // shared sum
    pthread_mutex_t sum_lock;
} shared_t;

static inline uint64_t solve_rec(uint32_t cols, uint32_t diag1, uint32_t diag2, uint32_t mask) {
    if (cols == mask) return 1;  // placed queens in all rows (n queens)

    uint64_t count = 0;
    uint32_t available = ~(cols | diag1 | diag2) & mask;
    while (available) {
        uint32_t bit = available & -available; // lowest set bit
        available -= bit;
        count += solve_rec(cols | bit,
        (diag1 | bit) << 1,
        (diag2 | bit) >> 1,
        mask);
    }
    return count;
}

static void *worker(void *arg) {
    shared_t *S = (shared_t *)arg;
    uint64_t local = 0;

    while (1) {
        int idx;

        pthread_mutex_lock(&S->lock);
        idx = S->next_job++;
        pthread_mutex_unlock(&S->lock);

        if (idx >= S->moves_count) break;

        uint32_t bit = S->first_moves[idx];

        // row 0 has queen at bit
        // next row recursion with updated masks
        local += solve_rec(bit, bit << 1, bit >> 1, S->mask);
    }

    pthread_mutex_lock(&S->sum_lock);
    S->total += local;
    pthread_mutex_unlock(&S->sum_lock);

    return NULL;
}

static void usage(const char *prog) {
    fprintf(stderr, "Usage: %s N THREADS\n", prog);
    fprintf(stderr, "  N: 1..15\n");
    fprintf(stderr, "  THREADS: >=1\n");
}

int main(int argc, char **argv) {
    if (argc != 3) {
        usage(argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    int threads = atoi(argv[2]);
    if (n < 1 || n > 15 || threads < 1) {
        usage(argv[0]);
        return 1;
    }

    shared_t S;
    S.n = n;
    S.mask = (n == 32) ? 0xFFFFFFFFu : ((1u << n) - 1u);
    S.next_job = 0;
    S.total = 0;

    pthread_mutex_init(&S.lock, NULL);
    pthread_mutex_init(&S.sum_lock, NULL);

    // create tasks: all possible placements in first row (n tasks)
    S.moves_count = n;
    S.first_moves = (uint32_t *)malloc(sizeof(uint32_t) * (size_t)n);
    if (!S.first_moves) {
        fprintf(stderr, "malloc failed\n");
        return 1;
    }
    for (int c = 0; c < n; c++) {
        S.first_moves[c] = (1u << c);
    }

    pthread_t *tids = (pthread_t *)malloc(sizeof(pthread_t) * (size_t)threads);
    if (!tids) {
        fprintf(stderr, "malloc failed\n");
        free(S.first_moves);
        return 1;
    }

    for (int i = 0; i < threads; i++) {
        if (pthread_create(&tids[i], NULL, worker, &S) != 0) {
            fprintf(stderr, "pthread_create failed\n");
            free(tids);
            free(S.first_moves);
            return 1;
        }
    }

    for (int i = 0; i < threads; i++) {
        pthread_join(tids[i], NULL);
    }

    printf("N=%d distinct solutions: %" PRIu64 "\n", n, S.total);

    free(tids);
    free(S.first_moves);
    pthread_mutex_destroy(&S.lock);
    pthread_mutex_destroy(&S.sum_lock);
    return 0;
}