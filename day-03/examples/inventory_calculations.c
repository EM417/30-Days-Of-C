#include <stdio.h>

int main(void)
{
    int initial_stock = 50;
    int sold_products = 12;
    int received_products = 20;

    double product_price = 750.50;

    int remaining_stock = initial_stock - sold_products;

    int updated_stock = remaining_stock + received_products;

    double sales_revenue = sold_products * product_price;

    int stock_condition = updated_stock > 10;

    printf("Initial stock: %d\n", initial_stock);
    printf("Sold products: %d\n", sold_products);
    printf("Remaining stock: %d\n", remaining_stock);
    printf("Received products: %d\n", received_products);
    printf("Updated stock: %d\n", updated_stock);

    printf("Sales revenue: %.2f\n", sales_revenue);

    printf("Stock above 10: %d\n", stock_condition);

    return 0;
}
