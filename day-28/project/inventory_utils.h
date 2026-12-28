#ifndef INVENTORY_UTILS_H
#define INVENTORY_UTILS_H

#include <stddef.h>

struct Product {
    int id;
    char name[50];
    int quantity;
};

typedef int (*ProductComparator)(const struct Product *,
                                 const struct Product *);
typedef void (*ProductHandler)(const struct Product *);

int compare_products_by_id(const void *left, const void *right);
int compare_products_by_quantity(const void *left, const void *right);

int sort_products(struct Product products[], size_t count,
                  ProductComparator comparator);

const struct Product *find_product_by_id(
    const struct Product products[],
    size_t count,
    int id
);

int process_products(const struct Product products[], size_t count,
                     ProductHandler handler);

int validate_product_code(const char *code);

#endif
