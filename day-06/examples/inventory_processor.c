#include <stdio.h>

int main(void)
{
    int product_count;
    int quantity;
    int total_quantity = 0;

    printf("=== INVENTORY PROCESSOR ===\n");

    printf("How many products do you want to register? ");

    if (scanf("%d", &product_count) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    if (product_count < 1 || product_count > 100)
    {
        printf("Product count must be between 1 and 100.\n");
        return 1;
    }

    for (int product = 1; product <= product_count; product++)
    {
        printf("\nEnter quantity for product %d: ", product);

        if (scanf("%d", &quantity) != 1)
        {
            printf("Invalid input.\n");
            return 1;
        }

        if (quantity < 0)
        {
            printf("Negative quantities are not allowed.\n");
            return 1;
        }

        total_quantity += quantity;

        printf("Product %d quantity: %d\n", product, quantity);

        if (quantity == 0)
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
    }

    printf("\n=== INVENTORY SUMMARY ===\n");
    printf("Products registered: %d\n", product_count);
    printf("Total units in inventory: %d\n", total_quantity);

    return 0;
}
