#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    size_t old_count = 3;
    size_t new_count = 6;

    if (new_count > SIZE_MAX / sizeof(int)) {
        fprintf(stderr, "Requested array is too large.\n");
        return 1;
    }

    int *values = malloc(old_count * sizeof *values);

    if (values == NULL) {
        fprintf(stderr, "Initial allocation failed.\n");
        return 1;
    }

    for (size_t i = 0; i < old_count; i++) {
        values[i] = (int)(i + 1);
    }

    int *temporary = realloc(values, new_count * sizeof *values);

    if (temporary == NULL) {
        /* The original values allocation is still valid. */
        fprintf(stderr, "Could not resize the array.\n");
        free(values);
        return 1;
    }

    values = temporary;

    for (size_t i = old_count; i < new_count; i++) {
        values[i] = (int)(i + 1);
    }

    for (size_t i = 0; i < new_count; i++) {
        printf("%d ", values[i]);
    }
    printf("\n");

    free(values);
    return 0;
}
