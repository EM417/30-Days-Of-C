#include <stdio.h>
#include <stdlib.h>

static int *create_quantity(void)
{
    int *quantity = malloc(sizeof *quantity);

    if (quantity == NULL)
    {
        return NULL;
    }

    *quantity = 100;
    return quantity;
}

int main(void)
{
    int *quantity = create_quantity();

    if (quantity == NULL)
    {
        return 1;
    }

    printf("Quantity: %d\\n", *quantity);

    free(quantity);
    quantity = NULL;

    return 0;
}
