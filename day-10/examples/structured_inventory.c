#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50

enum ProductCategory
{
    ELECTRONICS = 1,
    CLOTHING,
    FURNITURE,
    FOOD
};

struct Product
{
    int id;
    char name[MAX_NAME_LENGTH];
    int quantity;
    double price;
    enum ProductCategory category;
};

int read_line(char buffer[], size_t capacity)
{
    if (fgets(buffer, (int)capacity, stdin) == NULL)
    {
        return 0;
    }

    size_t length = strcspn(buffer, "\n");

    if (buffer[length] == '\n')
    {
        buffer[length] = '\0';
    }
    else
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            /* Discard the rest of an overlong line. */
        }

        if (length == capacity - 1)
        {
            return 0;
        }
    }

    if (buffer[0] == '\0')
    {
        return 0;
    }

    return 1;
}

void discard_input_line(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* Discard remaining characters. */
    }
}

int read_category(enum ProductCategory *category)
{
    int choice;

    printf("Category (1 Electronics, 2 Clothing, 3 Furniture, 4 Food): ");

    if (scanf("%d", &choice) != 1)
    {
        return 0;
    }

    discard_input_line();

    if (choice < ELECTRONICS || choice > FOOD)
    {
        return 0;
    }

    *category = (enum ProductCategory)choice;
    return 1;
}

void display_products(const struct Product products[], int count)
{
    printf("\n--- INVENTORY ---\n");

    for (int i = 0; i < count; i++)
    {
        printf("ID: %d | Name: %s | Quantity: %d | Price: %.2f | Category: %d\n",
               products[i].id,
               products[i].name,
               products[i].quantity,
               products[i].price,
               products[i].category);
    }
}

double calculate_inventory_value(const struct Product products[], int count)
{
    double total = 0.0;

    for (int i = 0; i < count; i++)
    {
        total += products[i].quantity * products[i].price;
    }

    return total;
}

int find_product_by_id(const struct Product products[], int count, int target_id)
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

int main(void)
{
    struct Product products[MAX_PRODUCTS];
    int count;

    printf("How many products do you want to register? ");

    if (scanf("%d", &count) != 1)
    {
        printf("Invalid product count.\n");
        return 1;
    }

    discard_input_line();

    if (count < 1 || count > MAX_PRODUCTS)
    {
        printf("Product count must be between 1 and %d.\n", MAX_PRODUCTS);
        return 1;
    }

    for (int i = 0; i < count; i++)
    {
        printf("\nProduct %d\n", i + 1);

        printf("ID: ");
        if (scanf("%d", &products[i].id) != 1 || products[i].id <= 0)
        {
            printf("Invalid product ID.\n");
            return 1;
        }
        discard_input_line();

        printf("Name: ");
        if (!read_line(products[i].name, sizeof products[i].name))
        {
            printf("Invalid or overlong product name.\n");
            return 1;
        }

        printf("Quantity: ");
        if (scanf("%d", &products[i].quantity) != 1 ||
            products[i].quantity < 0)
        {
            printf("Invalid quantity.\n");
            return 1;
        }
        discard_input_line();

        printf("Price: ");
        if (scanf("%lf", &products[i].price) != 1 ||
            products[i].price < 0.0)
        {
            printf("Invalid price.\n");
            return 1;
        }
        discard_input_line();

        if (!read_category(&products[i].category))
        {
            printf("Invalid category.\n");
            return 1;
        }
    }

    display_products(products, count);

    printf("\nTotal inventory value: %.2f\n",
           calculate_inventory_value(products, count));

    int target_id;

    printf("\nEnter a product ID to search: ");
    if (scanf("%d", &target_id) != 1)
    {
        printf("Invalid search ID.\n");
        return 1;
    }

    int index = find_product_by_id(products, count, target_id);

    if (index == -1)
    {
        printf("Product not found.\n");
    }
    else
    {
        printf("Found: %s, quantity: %d\n",
               products[index].name,
               products[index].quantity);
    }

    return 0;
}
