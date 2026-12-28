#include <stdio.h>
#include "product.h"
#include "storage.h"

#define MAX_PRODUCTS 100

int main(void)
{
    struct Product products[MAX_PRODUCTS];
    int count = load_products("products.txt", products, MAX_PRODUCTS);

    if (count < 0) {
        puts("No complete inventory was loaded.");
        puts("Create a valid products.txt file before running this example.");
        return 1;
    }

    printf("Loaded %d product(s).\n", count);

    for (int i = 0; i < count; i++) {
        display_product(&products[i]);
    }

    if (count < MAX_PRODUCTS) {
        products[count].id = 104;
        products[count].quantity = 12;
        snprintf(products[count].name,
                 sizeof products[count].name, "%s", "Monitor");
        count++;

        if (!save_products("products.txt", products, count)) {
            fprintf(stderr, "Could not save inventory.\n");
            return 1;
        }

        puts("Added Monitor and saved the inventory.");
    } else {
        puts("Inventory is full; no new product was added.");
    }

    return 0;
}
