#include <stdio.h>

static void display_quantity(int quantity)
{
    printf("Product quantity: %d\n", quantity);
}

static void check_quantity(int quantity)
{
    if (quantity < 10) {
        puts("Low stock.");
    } else {
        puts("Stock level acceptable.");
    }
}

static void process_product(int quantity, void (*callback)(int))
{
    if (callback != NULL) {
        callback(quantity);
    }
}

int main(void)
{
    process_product(5, display_quantity);
    process_product(5, check_quantity);
    return 0;
}
