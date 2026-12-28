#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stddef.h>

static int compare_ints(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

static int calculate_statistics(const int values[], size_t count)
{
    int *sorted;
    int minimum;
    int maximum;
    size_t mode_frequency = 1;
    double total = 0.0;
    double mean;
    double variance = 0.0;
    double median;

    if (values == NULL || count == 0 ||
        count > (size_t)-1 / sizeof *sorted) {
        return 0;
    }

    sorted = malloc(count * sizeof *sorted);
    if (sorted == NULL) {
        return 0;
    }

    minimum = values[0];
    maximum = values[0];

    for (size_t i = 0; i < count; ++i) {
        if (values[i] < 0) {
            free(sorted);
            return 0;
        }
        sorted[i] = values[i];
        total += (double)values[i];

        if (values[i] < minimum) minimum = values[i];
        if (values[i] > maximum) maximum = values[i];
    }

    qsort(sorted, count, sizeof *sorted, compare_ints);
    mean = total / (double)count;

    if (count % 2 == 1) {
        median = (double)sorted[count / 2];
    } else {
        median = ((double)sorted[count / 2 - 1] +
                  (double)sorted[count / 2]) / 2.0;
    }

    for (size_t i = 1; i < count; ++i) {
        size_t run = 1;
        while (i < count && sorted[i] == sorted[i - 1]) {
            ++run;
            ++i;
        }
        if (run > mode_frequency) {
            mode_frequency = run;
        }
    }

    for (size_t i = 0; i < count; ++i) {
        double difference = (double)values[i] - mean;
        variance += difference * difference;
    }
    variance /= (double)count;

    printf("\n--- Inventory Statistics ---\n");
    printf("Product count: %zu\n", count);
    printf("Total units: %.0f\n", total);
    printf("Mean quantity: %.4f\n", mean);
    printf("Median quantity: %.2f\n", median);
    printf("Minimum quantity: %d\n", minimum);
    printf("Maximum quantity: %d\n", maximum);
    printf("Population variance: %.4f\n", variance);
    printf("Population standard deviation: %.4f\n", sqrt(variance));

    if (mode_frequency == 1) {
        puts("Mode: none (all quantities occur once)");
    } else {
        printf("Mode value(s): ");
        for (size_t i = 0; i < count;) {
            size_t run = 1;
            size_t j = i + 1;
            while (j < count && sorted[j] == sorted[i]) {
                ++run;
                ++j;
            }
            if (run == mode_frequency) {
                printf("%d ", sorted[i]);
            }
            i = j;
        }
        puts("");
    }

    free(sorted);
    return 1;
}

int main(void)
{
    size_t count;
    int *quantities;

    printf("Number of product records (1-10000): ");
    if (scanf("%zu", &count) != 1 || count == 0 || count > 10000) {
        fprintf(stderr, "Invalid product count.\n");
        return 1;
    }

    quantities = malloc(count * sizeof *quantities);
    if (quantities == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    for (size_t i = 0; i < count; ++i) {
        printf("Quantity for product %zu: ", i + 1);
        if (scanf("%d", &quantities[i]) != 1 || quantities[i] < 0) {
            fprintf(stderr, "Invalid quantity. Enter a non-negative integer.\n");
            free(quantities);
            return 1;
        }
    }

    if (!calculate_statistics(quantities, count)) {
        fprintf(stderr, "Unable to calculate statistics.\n");
        free(quantities);
        return 1;
    }

    free(quantities);
    return 0;
}
