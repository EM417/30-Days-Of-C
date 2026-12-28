#include <limits.h>
#include <stdio.h>

int calculate_new_quantity(int current,
                           int requested,
                           int *result)
{
    if (result == NULL || current < 0 || requested < 0) {
        return 0;
    }

    if (requested > INT_MAX - current) {
        return 0;
    }

    *result = current + requested;
    return 1;
}

int main(void)
{
    int new_quantity;

    if (!calculate_new_quantity(12, 5, &new_quantity)) {
        fprintf(stderr, "Could not calculate the new quantity.\n");
        return 1;
    }

    printf("New quantity: %d\n", new_quantity);
    return 0;
}
