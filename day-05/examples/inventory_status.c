#include <stdio.h>

int main(void)
{
    int quantity;

    printf("=== INVENTORY STATUS CHECKER ===\n");

    printf("Enter product quantity: ");

    if (scanf("%d", &quantity) != 1)
    {
        printf("Invalid input. Please enter a whole number.\n");
        return 1;
    }

    if (quantity < 0)
    {
        printf("Invalid stock quantity.\n");
    }
    else if (quantity == 0)
    {
        printf("Status: Out of stock.\n");
    }
    else if (quantity < 5)
    {
        printf("Status: Critical stock.\n");
    }
    else if (quantity <= 10)
    {
        printf("Status: Low stock.\n");
    }
    else
    {
        printf("Status: Stock available.\n");
    }

    return 0;
}
