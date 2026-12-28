#include <stdio.h>

int main(void)
{
    int quantity;

    printf("Enter product quantity: ");

    if (scanf("%d", &quantity) != 1) {
        fprintf(stderr, "Error: enter a whole number.\n");
        return 1;
    }

    if (quantity < 0) {
        fprintf(stderr, "Error: quantity cannot be negative.\n");
        return 1;
    }

    printf("Accepted quantity: %d\n", quantity);
    return 0;
}
