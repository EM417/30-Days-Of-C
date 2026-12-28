#include <stdio.h>
#include <time.h>

int main(void)
{
    clock_t start = clock();
    if (start == (clock_t)-1) {
        fprintf(stderr, "CPU time measurement unavailable.\n");
        return 1;
    }

    volatile long long total = 0;

    for (long long i = 0; i < 10000000; i++) {
        total += i;
    }

    clock_t end = clock();
    if (end == (clock_t)-1) {
        fprintf(stderr, "CPU time measurement unavailable.\n");
        return 1;
    }

    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Total: %lld\n", total);
    printf("CPU time: %.6f seconds\n", elapsed);
    return 0;
}
