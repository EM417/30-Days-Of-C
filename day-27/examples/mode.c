#include <stdio.h>
#include <stddef.h>

int print_modes(const int values[], size_t count)
{
    size_t highest_frequency = 0;
    int has_mode = 0;

    if (values == NULL || count == 0) {
        return 0;
    }

    for (size_t i = 0; i < count; ++i) {
        size_t frequency = 0;

        if (values[i] < 0) {
            return 0;
        }

        for (size_t j = 0; j < count; ++j) {
            if (values[j] == values[i]) {
                ++frequency;
            }
        }

        if (frequency > highest_frequency) {
            highest_frequency = frequency;
        }
    }

    if (highest_frequency == 1) {
        puts("No mode: every value occurs once.");
        return 1;
    }

    printf("Mode value(s): ");
    for (size_t i = 0; i < count; ++i) {
        size_t frequency = 0;
        int appeared_earlier = 0;

        for (size_t j = 0; j < i; ++j) {
            if (values[j] == values[i]) {
                appeared_earlier = 1;
                break;
            }
        }

        if (appeared_earlier) {
            continue;
        }

        for (size_t j = 0; j < count; ++j) {
            if (values[j] == values[i]) {
                ++frequency;
            }
        }

        if (frequency == highest_frequency) {
            printf("%d ", values[i]);
            has_mode = 1;
        }
    }

    puts("");
    return has_mode;
}

int main(void)
{
    const int values[] = {10, 20, 20, 30, 40, 50, 50, 50, 60};

    if (!print_modes(values, sizeof values / sizeof values[0])) {
        fprintf(stderr, "Unable to calculate mode.\n");
        return 1;
    }

    return 0;
}
