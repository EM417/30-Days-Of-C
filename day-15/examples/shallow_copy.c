#include <stdio.h>
#include <stdlib.h>

struct Product
{
    int id;
    int *quantity;
};

int main(void)
{
    struct Product first = {101, NULL};

    first.quantity = malloc(sizeof *first.quantity);

    if (first.quantity == NULL)
    {
        return 1;
    }

    *first.quantity = 50;

    /* Shallow copy: both pointers refer to the same integer. */
    struct Product second = first;

    printf("First quantity: %d\\n", *first.quantity);
    printf("Second quantity: %d\\n", *second.quantity);

    /* Release the shared allocation exactly once. */
    free(first.quantity);
    first.quantity = NULL;
    second.quantity = NULL;

    return 0;
}
