#include <stdio.h>

int main(void)
{
    int values[] = {5, 10, 15, 20, 25};
    int *ptr = values;

    printf("Initial value: %d\n", *ptr);

    ptr++;
    printf("After ptr++: %d\n", *ptr);

    ptr += 2;
    printf("After ptr += 2: %d\n", *ptr);

    ptr--;
    printf("After ptr--: %d\n", *ptr);

    printf("Size of pointed-to element: %zu bytes\n", sizeof(*ptr));

    return 0;
}
