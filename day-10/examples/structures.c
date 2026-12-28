#include <stdio.h>

struct Product
{
    int id;
    char name[50];
    int quantity;
    double price;
};

void display_product(struct Product product)
{
    printf("ID: %d\n", product.id);
    printf("Name: %s\n", product.name);
    printf("Quantity: %d\n", product.quantity);
    printf("Price: %.2f\n", product.price);
}

void update_quantity(struct Product *product, int new_quantity)
{
    product->quantity = new_quantity;
}

int main(void)
{
    struct Product products[2] = {
        {1001, "Keyboard", 12, 45.50},
        {.id = 1002, .name = "Mouse", .quantity = 25, .price = 18.75}
    };

    display_product(products[0]);

    update_quantity(&products[1], 30);

    printf("\nAfter update:\n");
    display_product(products[1]);

    return 0;
}
