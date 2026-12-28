#include <stdio.h>
#include "product.h"

int main(void)
{
    struct Product product = {101, "Notebook", 25};

    display_product(&product);

    if (update_quantity(&product, 40)) {
        puts("\nQuantity updated.");
    } else {
        puts("\nQuantity update failed.");
    }

    display_product(&product);
    return 0;
}
