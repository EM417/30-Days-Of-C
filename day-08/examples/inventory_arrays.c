#include <stdio.h>

#define MAX_PRODUCTS 100

void display_quantities(int quantities[], int size);

long long calculate_total(int quantities[], int size);

double calculate_average(int quantities[], int size);

int find_highest_quantity(int quantities[], int size);


int main(void)
{
    int quantities[MAX_PRODUCTS];

    int product_count;

    printf("=== INVENTORY QUANTITY MANAGER ===\n");

    printf("Enter number of products (1-100): ");

    if (scanf("%d", &product_count) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    if (product_count < 1 || product_count > MAX_PRODUCTS)
    {
        printf("Invalid product count.\n");
        return 1;
    }

    for (int i = 0; i < product_count; i++)
    {
        printf("Enter quantity for product %d: ", i + 1);

        if (scanf("%d", &quantities[i]) != 1)
        {
            printf("Invalid input.\n");
            return 1;
        }

        if (quantities[i] < 0 || quantities[i] > 1000000)
        {
            printf("Invalid quantity.\n");
            return 1;
        }
    }

    printf("\n=== REGISTERED QUANTITIES ===\n");

    display_quantities(quantities, product_count);

    printf("\nTotal inventory: %lld\n",
           calculate_total(quantities, product_count));

    printf("Average quantity: %.2f\n",
           calculate_average(quantities, product_count));

    printf("Highest quantity: %d\n",
           find_highest_quantity(quantities, product_count));

    return 0;
}


void display_quantities(int quantities[], int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("Product %d: %d\n", i + 1, quantities[i]);
    }
}


long long calculate_total(int quantities[], int size)
{
    long long total = 0;

    for (int i = 0; i < size; i++)
    {
        total += quantities[i];
    }

    return total;
}


double calculate_average(int quantities[], int size)
{
    long long total = calculate_total(quantities, size);

    return (double) total / size;
}


int find_highest_quantity(int quantities[], int size)
{
    int highest = quantities[0];

    for (int i = 1; i < size; i++)
    {
        if (quantities[i] > highest)
        {
            highest = quantities[i];
        }
    }

    return highest;
}
