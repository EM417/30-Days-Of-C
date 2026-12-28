#include <stdio.h>
#include <stddef.h>

int calculate_mean(const int values[], size_t count, double *result)
{
    double total = 0.0;
    size_t i;

    if (values == NULL || result == NULL || count == 0) {
        return 0;
    }

    for (i = 0; i < count; ++i) {
        if (values[i] < 0) {
            return 0;
        }
        total += (double)values[i];
    }

    *result = total / (double)count;
    return 1;
}

int main(void)
{
    const int quantities[] = {10, 20, 20, 30, 40, 50, 50, 50, 60};
    double mean;

    if (!calculate_mean(quantities,
                        sizeof quantities / sizeof quantities[0], &mean)) {
        fprintf(stderr, "Unable to calculate mean.\n");
        return 1;
    }

    printf("Mean: %.4f\n", mean);
    return 0;
}
