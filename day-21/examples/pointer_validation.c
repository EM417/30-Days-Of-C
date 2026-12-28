#include <stdio.h>
#include <string.h>

struct Product {
    int id;
    char name[50];
    int quantity;
};

int validate_product(const struct Product *product)
{
    if (product == NULL) {
        return 0;
    }

    if (product->id <= 0 || product->quantity < 0) {
        return 0;
    }

    /* Ensure the fixed-size name buffer contains a terminator. */
    if (memchr(product->name, '\0', sizeof product->name) == NULL) {
        return 0;
    }

    if (product->name[0] == '\0') {
        return 0;
    }

    return 1;
}

int main(void)
{
    struct Product product = {101, "Keyboard", 12};

    if (!validate_product(&product)) {
        fprintf(stderr, "Invalid product record.\n");
        return 1;
    }

    printf("%s: %d units\n", product.name, product.quantity);
    return 0;
}
