#include <stdio.h>

int main(void)
{
    int values[] = {14, 28, 42, 56, 70};
    size_t index = 2;

    printf("Value at index %zu: %d\n", index, values[index]);
    return 0;
}
