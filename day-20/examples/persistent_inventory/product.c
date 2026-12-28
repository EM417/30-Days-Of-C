#include <stdio.h>
#include "product.h"

int is_valid_product(const struct Product *product)
{
    return product != NULL
        && product->id > 0
        && product->quantity >= 0
        && product->name[0] != '\0';
}

void display_product(const struct Product *product)
{
    if (!is_valid_product(product)) {
        puts("Invalid product.");
        return;
    }

    printf("ID: %d | Name: %s | Quantity: %d\n",
           product->id, product->name, product->quantity);
}
