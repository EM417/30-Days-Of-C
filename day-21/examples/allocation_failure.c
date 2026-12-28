#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    size_t count = 10;

    if (count > SIZE_MAX / sizeof(int)) {
        fprintf(stderr, "Requested allocation size is too large.\n");
        return 1;
    }

    int *values = malloc(count * sizeof *values);

    if (values == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    for (size_t i = 0; i < count; i++) {
        values[i] = (int)i;
    }

    printf("Allocated and initialized %zu integers.\n", count);
    free(values);
    return 0;
}
