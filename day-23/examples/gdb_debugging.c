#include <stdio.h>

int calculate_total(int quantity, int price)
{
    return quantity * price;
}

int main(void)
{
    int quantity = 5;
    int price = 20;
    int total = calculate_total(quantity, price);

    printf("Total: %d\n", total);
    return 0;
}
