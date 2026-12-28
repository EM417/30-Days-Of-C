#include <stdio.h>

int main(void)
{
    int quantity = 25;
    int *quantity_pointer = &quantity;

    printf("Quantity: %d\n", quantity);
    printf("Address of quantity: %p\n", (void *)&quantity);
    printf("Pointer value: %p\n", (void *)quantity_pointer);
    printf("Value through pointer: %d\n", *quantity_pointer);

    *quantity_pointer = 50;

    printf("Updated quantity: %d\n", quantity);

    return 0;
}
