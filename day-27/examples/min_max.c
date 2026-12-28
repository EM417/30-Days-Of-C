#include <stdio.h>
#include <stddef.h>

int find_min_max(const int values[], size_t count, int *minimum, int *maximum)
{
    if (values == NULL || minimum == NULL || maximum == NULL || count == 0) {
        return 0;
    }

    *minimum = values[0];
    *maximum = values[0];

    for (size_t i = 1; i < count; ++i) {
        if (values[i] < *minimum) {
            *minimum = values[i];
        }
        if (values[i] > *maximum) {
            *maximum = values[i];
        }
    }

    return 1;
}

int main(void)
{
    const int values[] = {10, 20, 20, 30, 40, 50, 50, 50, 60};
    int minimum;
    int maximum;

    if (!find_min_max(values, sizeof values / sizeof values[0],
                      &minimum, &maximum)) {
        fprintf(stderr, "Unable to find minimum and maximum.\n");
        return 1;
    }

    printf("Minimum: %d\nMaximum: %d\n", minimum, maximum);
    return 0;
}
