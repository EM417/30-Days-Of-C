#include <stdio.h>
#include "product.h"

int main(void)
{
    struct Product *keyboard =
        product_create(101, "Keyboard", 12, 24.50);

    if (keyboard == NULL) {
        fprintf(stderr, "Could not create product.\n");
        return 1;
    }

    if (product_set_quantity(keyboard, 15) != 0) {
        fprintf(stderr, "Could not update quantity.\n");
        product_destroy(keyboard);
        return 1;
    }

    int quantity;
    if (product_get_quantity(keyboard, &quantity) != 0) {
        fprintf(stderr, "Could not read quantity.\n");
        product_destroy(keyboard);
        return 1;
    }

    printf("Quantity: %d\n", quantity);
    printf("Inventory value: %.2f\n", product_value(keyboard));

    product_destroy(keyboard);
    keyboard = NULL;
    return 0;
}
