#include <stdio.h>

int main(void)
{
    int numbers[] = {10, 20, 30, 40, 50};
    int *ptr = numbers;

    printf("First element through array notation: %d\n", numbers[0]);
    printf("First element through pointer notation: %d\n", *ptr);

    printf("Second element through array notation: %d\n", numbers[1]);
    printf("Second element through pointer notation: %d\n", *(ptr + 1));

    printf("Array size in bytes: %zu\n", sizeof(numbers));
    printf("Pointer size in bytes: %zu\n", sizeof(ptr));

    return 0;
}
