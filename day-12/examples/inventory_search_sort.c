#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <math.h>

#define MAX_PRODUCTS 100

struct Product
{
    int id;
    char name[50];
    int quantity;
    double price;
};

int read_line(const char *prompt, char buffer[], size_t size)
{
    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL)
    {
        return 0;
    }

    size_t length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\n')
    {
        buffer[length - 1] = '\0';
    }
    else if (!feof(stdin))
    {
        int character;

        while ((character = getchar()) != '\n' && character != EOF)
        {
            /* Discard the rest of the oversized input line. */
        }

        return -1;
    }

    return 1;
}

int read_integer(const char *prompt, int minimum, int maximum, int *value)
{
    char buffer[128];

    while (1)
    {
        int status = read_line(prompt, buffer, sizeof(buffer));

        if (status == 0)
        {
            return 0;
        }

        if (status == -1)
        {
            printf("Input is too long. Try again.\n");
            continue;
        }

        char *end;
        errno = 0;

        long result = strtol(buffer, &end, 10);

        while (isspace((unsigned char)*end))
        {
            end++;
        }

        if (end == buffer || *end != '\0' || errno == ERANGE ||
            result < minimum || result > maximum)
        {
            printf("Invalid number. Try again.\n");
            continue;
        }

        *value = (int)result;
        return 1;
    }
}

int read_price(const char *prompt, double *value)
{
    char buffer[128];

    while (1)
    {
        int status = read_line(prompt, buffer, sizeof(buffer));

        if (status == 0)
        {
            return 0;
        }

        if (status == -1)
        {
            printf("Input is too long. Try again.\n");
            continue;
        }

        char *end;
        errno = 0;

        double result = strtod(buffer, &end);

        while (isspace((unsigned char)*end))
        {
            end++;
        }

        if (end == buffer || *end != '\0' || errno == ERANGE ||
            !isfinite(result) || result < 0.0)
        {
            printf("Invalid price. Enter a valid nonnegative number.\n");
            continue;
        }

        *value = result;
        return 1;
    }
}

int linear_search(
    const struct Product products[],
    int count,
    int target_id
)
{
    for (int i = 0; i < count; i++)
    {
        if (products[i].id == target_id)
        {
            return i;
        }
    }

    return -1;
}

int binary_search(
    const struct Product products[],
    int count,
    int target_id
)
{
    int low = 0;
    int high = count - 1;

    while (low <= high)
    {
        int middle = low + (high - low) / 2;

        if (products[middle].id == target_id)
        {
            return middle;
        }
        else if (target_id < products[middle].id)
        {
            high = middle - 1;
        }
        else
        {
            low = middle + 1;
        }
    }

    return -1;
}

void bubble_sort_by_id(struct Product products[], int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        int swapped = 0;

        for (int j = 0; j < count - 1 - i; j++)
        {
            if (products[j].id > products[j + 1].id)
            {
                struct Product temporary = products[j];
                products[j] = products[j + 1];
                products[j + 1] = temporary;
                swapped = 1;
            }
        }

        if (!swapped)
        {
            break;
        }
    }
}

void selection_sort_by_price(struct Product products[], int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        int minimum_index = i;

        for (int j = i + 1; j < count; j++)
        {
            if (products[j].price < products[minimum_index].price)
            {
                minimum_index = j;
            }
        }

        struct Product temporary = products[i];
        products[i] = products[minimum_index];
        products[minimum_index] = temporary;
    }
}

void display_product(const struct Product *product)
{
    printf("\nProduct ID: %d\n", product->id);
    printf("Name: %s\n", product->name);
    printf("Quantity: %d\n", product->quantity);
    printf("Price: %.2f\n", product->price);
}

void display_inventory(const struct Product products[], int count)
{
    if (count == 0)
    {
        printf("\nInventory is empty.\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        printf("\n--------------------\n");
        display_product(&products[i]);
    }
}

int add_product(struct Product products[], int *count)
{
    if (*count >= MAX_PRODUCTS)
    {
        printf("Inventory capacity reached.\n");
        return 1;
    }

    struct Product new_product;

    if (!read_integer("Enter product ID: ", 1, INT_MAX, &new_product.id))
    {
        return 0;
    }

    if (linear_search(products, *count, new_product.id) != -1)
    {
        printf("A product with that ID already exists.\n");
        return 1;
    }

    while (1)
    {
        int status = read_line(
            "Enter product name: ",
            new_product.name,
            sizeof(new_product.name)
        );

        if (status == 0)
        {
            return 0;
        }

        if (status == -1)
        {
            printf("Product name is too long. Try again.\n");
            continue;
        }

        int has_non_whitespace = 0;

        for (size_t i = 0; new_product.name[i] != '\0'; i++)
        {
            if (!isspace((unsigned char)new_product.name[i]))
            {
                has_non_whitespace = 1;
                break;
            }
        }

        if (!has_non_whitespace)
        {
            printf("Product name cannot be empty.\n");
            continue;
        }

        break;
    }

    if (!read_integer(
        "Enter quantity: ",
        0,
        INT_MAX,
        &new_product.quantity
    ))
    {
        return 0;
    }

    if (!read_price("Enter price: ", &new_product.price))
    {
        return 0;
    }

    products[*count] = new_product;
    (*count)++;

    printf("\nProduct successfully registered.\n");

    return 1;
}

void display_menu(void)
{
    printf("\n=== INVENTORY MANAGEMENT SYSTEM ===\n");
    printf("1. Add product\n");
    printf("2. Display inventory\n");
    printf("3. Search using linear search\n");
    printf("4. Search using binary search\n");
    printf("5. Sort by product ID\n");
    printf("6. Sort by price\n");
    printf("7. Exit\n");
}

int main(void)
{
    struct Product products[MAX_PRODUCTS];
    int count = 0;
    int choice;

    while (1)
    {
        display_menu();

        if (!read_integer("Choose an option: ", 1, 7, &choice))
        {
            printf("\nInput ended. Exiting.\n");
            break;
        }

        if (choice == 1)
        {
            if (!add_product(products, &count))
            {
                printf("\nInput ended. Exiting.\n");
                break;
            }
        }
        else if (choice == 2)
        {
            display_inventory(products, count);
        }
        else if (choice == 3 || choice == 4)
        {
            int target_id;

            if (!read_integer(
                "Enter product ID to search: ",
                1,
                INT_MAX,
                &target_id
            ))
            {
                printf("\nInput ended. Exiting.\n");
                break;
            }

            int result;

            if (choice == 3)
            {
                result = linear_search(products, count, target_id);
            }
            else
            {
                bubble_sort_by_id(products, count);
                result = binary_search(products, count, target_id);
            }

            if (result != -1)
            {
                printf("\nProduct found.\n");
                display_product(&products[result]);
            }
            else
            {
                printf("\nProduct not found.\n");
            }
        }
        else if (choice == 5)
        {
            bubble_sort_by_id(products, count);
            printf("\nInventory sorted by product ID.\n");
        }
        else if (choice == 6)
        {
            selection_sort_by_price(products, count);
            printf("\nInventory sorted by price.\n");
        }
        else if (choice == 7)
        {
            printf("\nExiting inventory system.\n");
            break;
        }
    }

    return 0;
}
