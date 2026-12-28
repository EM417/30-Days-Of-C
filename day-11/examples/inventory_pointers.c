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

void increase_quantity(struct Product *product, int amount)
{
    product->quantity += amount;
}

void swap_quantities(int *first, int *second)
{
    int temporary = *first;

    *first = *second;
    *second = temporary;
}

void display_product(const struct Product *product)
{
    printf("\nProduct ID: %d\n", product->id);
    printf("Name: %s\n", product->name);
    printf("Quantity: %d\n", product->quantity);
    printf("Price: %.2f\n", product->price);
}

int main(void)
{
    struct Product laptop = {
        .id = 1001,
        .name = "Laptop",
        .quantity = 15,
        .price = 750.50
    };

    struct Product mouse = {
        .id = 1002,
        .name = "Mouse",
        .quantity = 40,
        .price = 18.75
    };

    printf("--- ORIGINAL INVENTORY ---\n");

    display_product(&laptop);
    display_product(&mouse);

    update_quantity(&laptop, 25);
    increase_quantity(&mouse, 10);

    swap_quantities(&laptop.quantity, &mouse.quantity);

    printf("\n--- UPDATED INVENTORY ---\n");

    display_product(&laptop);
    display_product(&mouse);

    return 0;
}
