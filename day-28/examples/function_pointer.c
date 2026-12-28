#include <stdio.h>

static int add(int a, int b)
{
    return a + b;
}

static int subtract(int a, int b)
{
    return a - b;
}

int main(void)
{
    int (*operation)(int, int) = add;

    printf("Addition: %d\n", operation(20, 10));

    operation = subtract;
    printf("Subtraction: %d\n", operation(20, 10));

    return 0;
}
