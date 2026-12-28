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
    struct Product second = {0, NULL};

    first.quantity = malloc(sizeof *first.quantity);

    if (first.quantity == NULL)
    {
        return 1;
    }

    *first.quantity = 50;

    second.id = first.id;
    second.quantity = malloc(sizeof *second.quantity);

    if (second.quantity == NULL)
    {
        free(first.quantity);
        return 1;
    }

    *second.quantity = *first.quantity;

    printf("First quantity: %d\\n", *first.quantity);
    printf("Second quantity: %d\\n", *second.quantity);

    free(first.quantity);
    free(second.quantity);

    first.quantity = NULL;
    second.quantity = NULL;

    return 0;
}
