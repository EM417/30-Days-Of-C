#include "inventory_utils.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

int compare_products_by_id(const void *left, const void *right)
{
    const struct Product *a = left;
    const struct Product *b = right;
    return (a->id > b->id) - (a->id < b->id);
}

int compare_products_by_quantity(const void *left, const void *right)
{
    const struct Product *a = left;
    const struct Product *b = right;
    return (a->quantity > b->quantity) - (a->quantity < b->quantity);
}

int sort_products(struct Product products[], size_t count,
                  ProductComparator comparator)
{
    if ((products == NULL && count != 0) || comparator == NULL) {
        return 0;
    }

    qsort(products, count, sizeof *products, comparator);
    return 1;
}

const struct Product *find_product_by_id(
    const struct Product products[],
    size_t count,
    int id
)
{
    struct Product key = {0};

    if (products == NULL || count == 0) {
        return NULL;
    }

    key.id = id;
    return bsearch(&key, products, count, sizeof *products,
                   compare_products_by_id);
}

int process_products(const struct Product products[], size_t count,
                     ProductHandler handler)
{
    if ((products == NULL && count != 0) || handler == NULL) {
        return 0;
    }

    for (size_t i = 0; i < count; ++i) {
        handler(&products[i]);
    }

    return 1;
}

int validate_product_code(const char *code)
{
    if (code == NULL || code[0] == '\0') {
        return 0;
    }

    for (size_t i = 0; code[i] != '\0'; ++i) {
        unsigned char character = (unsigned char)code[i];

        if (!isalnum(character)) {
            return 0;
        }
    }

    return 1;
}
