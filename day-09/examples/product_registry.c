#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50

int read_line(char text[], size_t capacity);

void discard_input_line(void);

void display_products(
    char names[][MAX_NAME_LENGTH],
    int quantities[],
    int size
);

int find_product(
    char names[][MAX_NAME_LENGTH],
    int size,
    const char target[]
);


int main(void)
{
    char product_names[MAX_PRODUCTS][MAX_NAME_LENGTH];

    int quantities[MAX_PRODUCTS];

    int product_count;

    char search_name[MAX_NAME_LENGTH];

    printf("=== PRODUCT REGISTRY ===\n");

    printf("Enter number of products (1-100): ");

    if (scanf("%d", &product_count) != 1)
    {
        printf("Invalid product count.\n");
        return 1;
    }

    discard_input_line();

    if (product_count < 1 || product_count > MAX_PRODUCTS)
    {
        printf("Product count is outside the permitted range.\n");
        return 1;
    }

    for (int i = 0; i < product_count; i++)
    {
        printf("\nEnter product %d name: ", i + 1);

        if (!read_line(product_names[i], MAX_NAME_LENGTH))
        {
            printf("Invalid or excessively long product name.\n");
            return 1;
        }

        printf("Enter product quantity: ");

        if (scanf("%d", &quantities[i]) != 1)
        {
            printf("Invalid quantity.\n");
            return 1;
        }

        discard_input_line();

        if (quantities[i] < 0)
        {
            printf("Quantity cannot be negative.\n");
            return 1;
        }
    }

    printf("\n=== REGISTERED PRODUCTS ===\n");

    display_products(product_names, quantities, product_count);

    printf("\nEnter a product name to search: ");

    if (!read_line(search_name, MAX_NAME_LENGTH))
    {
        printf("Invalid search name.\n");
        return 1;
    }

    int result = find_product(
        product_names,
        product_count,
        search_name
    );

    if (result != -1)
    {
        printf("\nProduct found!\n");
        printf("Name: %s\n", product_names[result]);
        printf("Quantity: %d\n", quantities[result]);
        printf("Array index: %d\n", result);
    }
    else
    {
        printf("\nProduct not found.\n");
    }

    return 0;
}


int read_line(char text[], size_t capacity)
{
    if (fgets(text, (int) capacity, stdin) == NULL)
    {
        return 0;
    }

    size_t newline_position = strcspn(text, "\n");

    if (text[newline_position] == '\n')
    {
        text[newline_position] = '\0';
    }
    else
    {
        int next_character = getchar();

        if (next_character != '\n' && next_character != EOF)
        {
            while (
                next_character != '\n' &&
                next_character != EOF
            )
            {
                next_character = getchar();
            }

            return 0;
        }
    }

    return text[0] != '\0';
}


void discard_input_line(void)
{
    int character;

    while ((character = getchar()) != '\n' && character != EOF)
    {
        /* Discard remaining characters in the input line. */
    }
}


void display_products(
    char names[][MAX_NAME_LENGTH],
    int quantities[],
    int size
)
{
    for (int i = 0; i < size; i++)
    {
        printf(
            "Product %d: %s | Quantity: %d\n",
            i + 1,
            names[i],
            quantities[i]
        );
    }
}


int find_product(
    char names[][MAX_NAME_LENGTH],
    int size,
    const char target[]
)
{
    for (int i = 0; i < size; i++)
    {
        if (strcmp(names[i], target) == 0)
        {
            return i;
        }
    }

    return -1;
}
