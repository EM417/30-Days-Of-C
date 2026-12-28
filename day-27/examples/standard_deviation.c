#include <stdio.h>
#include <math.h>
#include <stddef.h>

int population_standard_deviation(const int values[], size_t count,
                                  double *result)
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

    *result = sqrt(squared_deviations / (double)count);
    return 1;
}

int main(void)
{
    const int values[] = {10, 20, 20, 30, 40, 50, 50, 50, 60};
    double deviation;

    if (!population_standard_deviation(values,
            sizeof values / sizeof values[0], &deviation)) {
        fprintf(stderr, "Unable to calculate standard deviation.\n");
        return 1;
    }

    printf("Population standard deviation: %.4f\n", deviation);
    return 0;
}
