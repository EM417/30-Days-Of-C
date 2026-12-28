#include <stdio.h>
#include "product.h"

int product_set_quantity(Product *product, int quantity)
{
    if (product == NULL || quantity < 0) {
        return -1;
    }

    product->quantity = quantity;
    return 0;
}

double product_value(const Product *product)
{
    if (product == NULL) {
        return 0.0;
    }

    return (double)product->quantity * product->price;
}
