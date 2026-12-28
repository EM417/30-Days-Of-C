#include <stdio.h>

struct Product
{
    int id;
    char name[50];
    int quantity;
    double price;
};

void update_quantity(struct Product *product, int new_quantity)
{
    product->quantity = new_quantity;
}

void display_product(const struct Product *product)
{
    printf("ID: %d\n", product->id);
    printf("Name: %s\n", product->name);
    printf("Quantity: %d\n", product->quantity);
    printf("Price: %.2f\n", product->price);
}

int main(void)
{
    struct Product laptop = {
        .id = 1001,
        .name = "Gaming Laptop",
        .quantity = 15,
        .price = 750.50
    };

    struct Product *product_pointer = &laptop;

    display_product(product_pointer);

    update_quantity(product_pointer, 30);

    printf("\nAfter update:\n");
    display_product(product_pointer);

    return 0;
}
