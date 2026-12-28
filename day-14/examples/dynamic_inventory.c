#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

struct Product
{
    int id;
    char name[50];
    int quantity;
};

int main(void)
{
    size_t capacity;

    printf("How many products do you want to register? ");

    if (scanf("%zu", &capacity) != 1 || capacity == 0)
    {
        printf("Invalid product count.\n");
        return 1;
    }

    if (capacity > SIZE_MAX / sizeof(struct Product))
    {
        printf("Requested capacity is too large.\n");
        return 1;
    }

    struct Product *products = calloc(
        capacity,
        sizeof(struct Product)
    );

    if (products == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    for (size_t i = 0; i < capacity; i++)
    {
        printf("\nRegister product %zu\n", i + 1);
        printf("Product ID: ");

        if (scanf("%d", &products[i].id) != 1 ||
            products[i].id <= 0)
        {
            printf("Invalid product ID.\n");
            free(products);
            return 1;
        }

        for (size_t j = 0; j < i; j++)
        {
            if (products[j].id == products[i].id)
            {
                printf("Duplicate product ID.\n");
                free(products);
                return 1;
            }
        }

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            /* Discard remaining input. */
        }

        printf("Product name: ");

        if (fgets(products[i].name,
                  sizeof(products[i].name),
                  stdin) == NULL)
        {
            printf("Unable to read product name.\n");
            free(products);
            return 1;
        }

        char *newline = strchr(products[i].name, '\n');

        if (newline != NULL)
        {
            *newline = '\0';
        }
        else
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                /* Discard excess input. */
            }
        }

        if (products[i].name[0] == '\0')
        {
            printf("Product name cannot be empty.\n");
            free(products);
            return 1;
        }

        printf("Quantity: ");

        if (scanf("%d", &products[i].quantity) != 1 ||
            products[i].quantity < 0)
        {
            printf("Invalid quantity.\n");
            free(products);
            return 1;
        }
    }

    printf("\n=== INVENTORY RECORDS ===\n");

    long long total_quantity = 0;

    for (size_t i = 0; i < capacity; i++)
    {
        printf("\nProduct ID: %d\n", products[i].id);
        printf("Name: %s\n", products[i].name);
        printf("Quantity: %d\n", products[i].quantity);

        total_quantity += products[i].quantity;
    }

    printf("\nTotal quantity: %lld\n", total_quantity);
    printf("\nMemory allocation completed for %zu products.\n",
           capacity);

    free(products);
    products = NULL;

    printf("Allocated memory released successfully.\n");

    return 0;
}
