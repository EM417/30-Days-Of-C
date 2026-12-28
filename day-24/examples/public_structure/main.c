#include <stdio.h>
#include "product.h"

int main(void)
{
    Product keyboard = {101, "Keyboard", 12, 24.50};

    if (product_set_quantity(&keyboard, 15) != 0) {
        fprintf(stderr, "Could not update quantity.\n");
        return 1;
    }

    printf("Product: %s\n", keyboard.name);
    printf("Quantity: %d\n", keyboard.quantity);
    printf("Inventory value: %.2f\n", product_value(&keyboard));

    /* The caller can still bypass the function and change this field. */
    keyboard.quantity = -500;

    printf("Direct field modification: %d\n", keyboard.quantity);
    return 0;
}
