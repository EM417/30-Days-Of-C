#include <stdio.h>
#include <stddef.h>

struct Product {
    int id;
    int quantity;
};

typedef void (*ProductHandler)(const struct Product *);

static void display_product(const struct Product *product)
{
    printf("ID: %d | Quantity: %d\n", product->id, product->quantity);
}

static void inspect_product(const struct Product *product)
{
    if (product->quantity < 10) {
        printf("Product %d requires replenishment.\n", product->id);
    }
}

static int process_products(const struct Product products[],
                            size_t count, ProductHandler handler)
{
    if ((products == NULL && count != 0) || handler == NULL) {
        return 0;
    }

    for (size_t i = 0; i < count; ++i) {
        handler(&products[i]);
    }

    return 1;
}

int main(void)
{
    const struct Product products[] = {
        {101, 5},
        {102, 50},
        {103, 8}
    };
    const size_t count = sizeof products / sizeof products[0];

    puts("Product listing:");
    if (!process_products(products, count, display_product)) {
        return 1;
    }

    puts("\nStock inspection:");
    if (!process_products(products, count, inspect_product)) {
        return 1;
    }

    return 0;
}
