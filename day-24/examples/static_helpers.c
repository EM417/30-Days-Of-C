#include <stdio.h>

static int is_valid_quantity(int quantity)
{
    return quantity >= 0;
}

int main(void)
{
    int quantity = 25;

    if (is_valid_quantity(quantity)) {
        printf("Accepted quantity: %d\n", quantity);
    } else {
        printf("Quantity is invalid.\n");
    }

    return 0;
}
