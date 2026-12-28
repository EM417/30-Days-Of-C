#include <stdio.h>
#include <stddef.h>
#include "inventory_utils.h"

static void display_product(const struct Product *product)
{
    printf("ID: %d | Name: %s | Quantity: %d\n",
           product->id, product->name, product->quantity);
}

static void inspect_stock(const struct Product *product)
{
    if (product->quantity < 10) {
        printf("Low stock: %s (ID %d)\n",
               product->name, product->id);
    }
}

int main(void)
{
    struct Product products[] = {
        {103, "Keyboard", 8},
        {101, "Laptop", 5},
        {102, "Monitor", 25}
    };
    const size_t count = sizeof products / sizeof products[0];
    const struct Product *found;

    if (!validate_product_code("KB102")) {
        fprintf(stderr, "Invalid product code.\n");
        return 1;
    }

    if (!sort_products(products, count, compare_products_by_id)) {
        fprintf(stderr, "Unable to sort products.\n");
        return 1;
    }

    puts("Products sorted by ID:");
    if (!process_products(products, count, display_product)) {
        return 1;
    }

    found = find_product_by_id(products, count, 102);
    if (found != NULL) {
        printf("\nSearch result: %s, quantity %d\n",
               found->name, found->quantity);
    }

    puts("\nStock inspection:");
    if (!process_products(products, count, inspect_stock)) {
        return 1;
    }

    if (!sort_products(products, count, compare_products_by_quantity)) {
        return 1;
    }

    puts("\nProducts sorted by quantity:");
    return process_products(products, count, display_product) ? 0 : 1;
}
