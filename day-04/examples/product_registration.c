#include <stdio.h>

int main(void)
{
    int product_id;
    int quantity;

    double price;

    char category;

    printf("=== PRODUCT REGISTRATION ===\n");

    printf("Enter product ID: ");

    if (scanf("%d", &product_id) != 1)
    {
        printf("Invalid product ID.\n");
        return 1;
    }

    printf("Enter product quantity: ");

    if (scanf("%d", &quantity) != 1)
    {
        printf("Invalid quantity.\n");
        return 1;
    }

    printf("Enter product price: ");

    if (scanf("%lf", &price) != 1)
    {
        printf("Invalid price.\n");
        return 1;
    }

    printf("Enter product category: ");

    if (scanf(" %c", &category) != 1)
    {
        printf("Invalid category.\n");
        return 1;
    }

    printf("\n=== PRODUCT DETAILS ===\n");

    printf("Product ID: %d\n", product_id);
    printf("Quantity: %d\n", quantity);
    printf("Price: %.2f\n", price);
    printf("Category: %c\n", category);

    return 0;
}
