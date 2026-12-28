#include <stdio.h>
#include <stdarg.h>
#include <limits.h>

static int calculate_total(size_t count, int *result, ...)
{
    va_list arguments;
    long long total = 0;

    if (result == NULL) {
        return 0;
    }

    va_start(arguments, result);

    for (size_t i = 0; i < count; ++i) {
        total += va_arg(arguments, int);
    }

    va_end(arguments);

    if (total < INT_MIN || total > INT_MAX) {
        return 0;
    }

    *result = (int)total;
    return 1;
}

int main(void)
{
    int total;

    if (!calculate_total(4, &total, 10, 20, 30, 40)) {
        fprintf(stderr, "Unable to calculate total.\n");
        return 1;
    }

    printf("Total: %d\n", total);
    return 0;
}
