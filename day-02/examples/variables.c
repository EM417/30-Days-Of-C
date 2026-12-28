#include <stdio.h>

int main(void)
{
    int product_id = 1001;
    int product_quantity = 15;

    double product_price = 750.50;

    char product_category = 'E';

    const int minimum_stock = 5;

    printf("Product ID: %d\n", product_id);
    printf("Product quantity: %d\n", product_quantity);
    printf("Product price: %.2f\n", product_price);
    printf("Product category: %c\n", product_category);
    printf("Minimum stock: %d\n", minimum_stock);

    return 0;
}
