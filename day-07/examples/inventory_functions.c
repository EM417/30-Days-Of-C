#include <stdio.h>

/* Function declarations */
int is_valid_product_count(int count);

int is_valid_quantity(int quantity);

void display_stock_status(int quantity);

void display_inventory_summary(int product_count, long long total_quantity);


int main(void)
{
    int product_count;
    int quantity;
    long long total_quantity = 0;

    printf("=== INVENTORY MANAGEMENT SYSTEM ===\n");

    printf("Enter number of products: ");

    if (scanf("%d", &product_count) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    if (!is_valid_product_count(product_count))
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

        if (!is_valid_quantity(quantity))
        {
            printf("Invalid quantity. Enter a value between 0 and 1000000.\n");
            return 1;
        }

        total_quantity += quantity;

        printf("Product %d quantity: %d\n", product, quantity);

        display_stock_status(quantity);
    }

    display_inventory_summary(product_count, total_quantity);

    return 0;
}


/* Checks whether the product count is within the permitted range */
int is_valid_product_count(int count)
{
    return count >= 1 && count <= 100;
}


/* Checks whether a product quantity is valid */
int is_valid_quantity(int quantity)
{
    return quantity >= 0 && quantity <= 1000000;
}


/* Displays the stock classification */
void display_stock_status(int quantity)
{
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


/* Displays the final inventory summary */
void display_inventory_summary(int product_count, long long total_quantity)
{
    printf("\n=== INVENTORY SUMMARY ===\n");

    printf("Products registered: %d\n", product_count);

    printf("Total units in inventory: %lld\n", total_quantity);
}
