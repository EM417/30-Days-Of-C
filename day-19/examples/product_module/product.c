#include <stdio.h>
#include "product.h"

static int is_valid_product(const struct Product *product)
{
    return product != NULL
        && product->id > 0
        && product->name[0] != '\0'
        && product->quantity >= 0;
}

void display_product(const struct Product *product)
{
    if (!is_valid_product(product)) {
        puts("Cannot display an invalid product.");
        return;
    }

    printf("ID: %d\n", product->id);
    printf("Name: %s\n", product->name);
    printf("Quantity: %d\n", product->quantity);
}

int update_quantity(struct Product *product, int quantity)
{
    if (!is_valid_product(product) || quantity < 0) {
        return 0;
    }

    product->quantity = quantity;
    return 1;
}
