#include <limits.h>
#include <stdio.h>

int add_nonnegative(int left, int right, int *result)
{
    if (result == NULL || left < 0 || right < 0) {
        return 0;
    }

    /* Check before adding so signed overflow never occurs. */
    if (right > INT_MAX - left) {
        return 0;
    }

    *result = left + right;
    return 1;
}

int main(void)
{
    int total;

    if (!add_nonnegative(100, 250, &total)) {
        fprintf(stderr, "Addition is invalid or would overflow.\n");
        return 1;
    }

    printf("Total: %d\n", total);

    if (!add_nonnegative(INT_MAX, 1, &total)) {
        printf("Boundary test correctly rejected an overflowing sum.\n");
    }

    return 0;
}
