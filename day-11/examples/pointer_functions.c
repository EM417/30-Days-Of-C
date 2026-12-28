#include <stdio.h>

void change_quantity(int *quantity)
{
    *quantity = 100;
}

void swap_values(int *first, int *second)
{
    int temporary = *first;

    *first = *second;
    *second = temporary;
}

int main(void)
{
    int stock = 25;
    int product_a = 15;
    int product_b = 40;

    change_quantity(&stock);
    swap_values(&product_a, &product_b);

    printf("Updated stock: %d\n", stock);
    printf("Product A: %d\n", product_a);
    printf("Product B: %d\n", product_b);

    return 0;
}
