#include <stdio.h>
#include <string.h>

int main(void)
{
    int source[] = {10, 20, 30, 40};
    int destination[4] = {0};

    memcpy(destination, source, sizeof source);

    for (size_t i = 0; i < sizeof destination / sizeof destination[0]; ++i) {
        printf("%d ", destination[i]);
    }
    puts("");

    /* memmove safely handles overlapping regions. */
    memmove(&destination[1], &destination[0],
            3 * sizeof destination[0]);

    for (size_t i = 0; i < sizeof destination / sizeof destination[0]; ++i) {
        printf("%d ", destination[i]);
    }
    puts("");

    memset(destination, 0, sizeof destination);
    printf("First element after memset: %d\n", destination[0]);

    return 0;
}
