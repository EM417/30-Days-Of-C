#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <stddef.h>

#define MAX_PRODUCTS 50
#define MAX_QUANTITY 1000000

struct Product
{
    int id;
    char name[50];
    int quantity;
};

int read_line(const char *prompt, char buffer[], size_t size)
{
    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL)
    {
        return 0;
    }

    char *newline = strchr(buffer, '\n');

    if (newline != NULL)
    {
        *newline = '\0';
    }
    else
    {
        int character = getchar();

        if (character != '\n' && character != EOF)
        {
            while ((character = getchar()) != '\n' &&
                   character != EOF)
            {
                /* Discard excess input. */
            }

            return -1;
        }
    }

    return 1;
}

int read_integer(
    const char *prompt,
    int minimum,
    int maximum,
    int *value
)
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

        if (end == buffer ||
            *end != '\0' ||
            errno == ERANGE ||
            result < minimum ||
            result > maximum)
        {
            printf("Invalid input. Try again.\n");
            continue;
        }

        *value = (int)result;
        return 1;
    }
}

struct Product *find_product(
    struct Product *products,
    size_t count,
    int target_id
)
{
    struct Product *end = products + count;

    for (struct Product *current = products;
         current < end;
         current++)
    {
        if (current->id == target_id)
        {
            return current;
        }
    }

    return NULL;
}

void display_products(
    const struct Product *products,
    size_t count
)
{
    const struct Product *end = products + count;

    printf("\n=== INVENTORY RECORDS ===\n");

    for (const struct Product *current = products;
         current < end;
         current++)
    {
        printf("\n----------------------\n");
        printf("Product ID: %d\n", current->id);
        printf("Name: %s\n", current->name);
        printf("Quantity: %d\n", current->quantity);
    }
}

long long calculate_total_quantity(
    const struct Product *products,
    size_t count
)
{
    long long total = 0;
    const struct Product *end = products + count;

    for (const struct Product *current = products;
         current < end;
         current++)
    {
        total += current->quantity;
    }

    return total;
}

int increase_quantity(struct Product *product, int amount)
{
    if (product == NULL)
    {
        return 0;
    }

    if (amount > MAX_QUANTITY - product->quantity)
    {
        return 0;
    }

    product->quantity += amount;
    return 1;
}

int main(void)
{
    struct Product products[MAX_PRODUCTS];
    int product_count;

    if (!read_integer(
        "How many products do you want to register? ",
        1,
        MAX_PRODUCTS,
        &product_count
    ))
    {
        printf("\nInput ended.\n");
        return 1;
    }

    for (int i = 0; i < product_count; i++)
    {
        struct Product *current = products + i;

        printf("\nRegister product %d\n", i + 1);

        if (!read_integer(
            "Product ID: ",
            1,
            INT_MAX,
            &current->id
        ))
        {
            printf("\nInput ended.\n");
            return 1;
        }

        if (find_product(products, (size_t)i, current->id) != NULL)
        {
            printf("Duplicate product ID. Restart the program.\n");
            return 1;
        }

        while (1)
        {
            int status = read_line(
                "Product name: ",
                current->name,
                sizeof(current->name)
            );

            if (status == 0)
            {
                printf("\nInput ended.\n");
                return 1;
            }

            if (status == -1)
            {
                printf("Name is too long. Try again.\n");
                continue;
            }

            int has_content = 0;

            for (size_t j = 0; current->name[j] != '\0'; j++)
            {
                if (!isspace((unsigned char)current->name[j]))
                {
                    has_content = 1;
                    break;
                }
            }

            if (!has_content)
            {
                printf("Name cannot be empty.\n");
                continue;
            }

            break;
        }

        if (!read_integer(
            "Product quantity: ",
            0,
            MAX_QUANTITY,
            &current->quantity
        ))
        {
            printf("\nInput ended.\n");
            return 1;
        }
    }

    display_products(products, (size_t)product_count);

    long long total = calculate_total_quantity(
        products,
        (size_t)product_count
    );

    printf("\nTotal inventory quantity: %lld\n", total);

    int target_id;

    if (!read_integer(
        "\nEnter a product ID to search: ",
        1,
        INT_MAX,
        &target_id
    ))
    {
        printf("\nInput ended.\n");
        return 1;
    }

    struct Product *found = find_product(
        products,
        (size_t)product_count,
        target_id
    );

    if (found != NULL)
    {
        printf("\nProduct found:\n");
        printf("Name: %s\n", found->name);
        printf("Quantity: %d\n", found->quantity);

        int amount;

        if (!read_integer(
            "\nEnter quantity to add: ",
            1,
            MAX_QUANTITY,
            &amount
        ))
        {
            printf("\nInput ended.\n");
            return 1;
        }

        if (increase_quantity(found, amount))
        {
            printf("\nQuantity updated successfully.\n");
            printf("New quantity: %d\n", found->quantity);
        }
        else
        {
            printf("\nQuantity limit exceeded.\n");
        }
    }
    else
    {
        printf("\nProduct not found.\n");
    }

    if (product_count >= 2)
    {
        struct Product *first = &products[0];
        struct Product *last = &products[product_count - 1];

        ptrdiff_t distance = last - first;

        printf("\nPointer distance: %td elements\n", distance);
    }

    printf("\n=== FINAL INVENTORY ===\n");
    display_products(products, (size_t)product_count);

    return 0;
}
