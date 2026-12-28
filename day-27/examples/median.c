#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

static int compare_ints(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

int calculate_median(const int values[], size_t count, double *result)
{
    int *copy;
    size_t middle;

    if (values == NULL || result == NULL || count == 0 ||
        count > (size_t)-1 / sizeof *copy) {
        return 0;
    }

    copy = malloc(count * sizeof *copy);
    if (copy == NULL) {
        return 0;
    }

    for (size_t i = 0; i < count; ++i) {
        if (values[i] < 0) {
            free(copy);
            return 0;
        }
        copy[i] = values[i];
    }

    qsort(copy, count, sizeof *copy, compare_ints);
    middle = count / 2;

    if (count % 2 == 1) {
        *result = (double)copy[middle];
    } else {
        *result = ((double)copy[middle - 1] + (double)copy[middle]) / 2.0;
    }

    free(copy);
    return 1;
}

int main(void)
{
    const int values[] = {40, 10, 50, 20, 60, 20, 30, 50, 50};
    double median;

    if (!calculate_median(values, sizeof values / sizeof values[0], &median)) {
        fprintf(stderr, "Unable to calculate median.\n");
        return 1;
    }

    printf("Median: %.2f\n", median);
    return 0;
}
