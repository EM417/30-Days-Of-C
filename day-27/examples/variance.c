#include <stdio.h>
#include <stddef.h>

int population_variance(const int values[], size_t count, double *result)
{
    double mean = 0.0;
    double squared_deviations = 0.0;

    if (values == NULL || result == NULL || count == 0) {
        return 0;
    }

    for (size_t i = 0; i < count; ++i) {
        if (values[i] < 0) {
            return 0;
        }
        mean += (double)values[i];
    }
    mean /= (double)count;

    for (size_t i = 0; i < count; ++i) {
        double difference = (double)values[i] - mean;
        squared_deviations += difference * difference;
    }

    *result = squared_deviations / (double)count;
    return 1;
}

int main(void)
{
    const int values[] = {10, 20, 20, 30, 40, 50, 50, 50, 60};
    double variance;

    if (!population_variance(values, sizeof values / sizeof values[0],
                             &variance)) {
        fprintf(stderr, "Unable to calculate population variance.\n");
        return 1;
    }

    printf("Population variance: %.4f\n", variance);
    return 0;
}
