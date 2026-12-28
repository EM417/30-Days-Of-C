#include <stdio.h>

int main(void)
{
    int quantity = 12;
    double price = 4.50;

    /* Explicit conversion makes the intended calculation clear. */
    double total = (double)quantity * price;

    printf("Total value: %.2f\n", total);
    return 0;
}
