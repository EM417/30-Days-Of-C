#include <stdio.h>
#include <stdlib.h>
#include "product.h"

struct Product {
    int id;
    char name[50];
    int quantity;
    double price;
};

struct Product *product_create(int id, const char *name,
                               int quantity, double price)
{
    if (id <= 0 || name == NULL || name[0] == '\0' ||
        quantity < 0 || price < 0.0) {
        return NULL;
    }

    struct Product *product = malloc(sizeof *product);
    if (product == NULL) {
        return NULL;
    }

    int written = snprintf(product->name, sizeof product->name, "%s", name);
    if (written < 0 || (size_t)written >= sizeof product->name) {
        free(product);
        return NULL;
    }

    product->id = id;
    product->quantity = quantity;
    product->price = price;
    return product;
}

void product_destroy(struct Product *product)
{
    free(product);
}

int product_set_quantity(struct Product *product, int quantity)
{
    if (product == NULL || quantity < 0) {
        return -1;
    }

    product->quantity = quantity;
    return 0;
}

int product_get_quantity(const struct Product *product, int *quantity)
{
    if (product == NULL || quantity == NULL) {
        return -1;
    }

    *quantity = product->quantity;
    return 0;
}

double product_value(const struct Product *product)
{
    if (product == NULL) {
        return 0.0;
    }

    return (double)product->quantity * product->price;
}
