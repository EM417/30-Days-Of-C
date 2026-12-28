#include <stdio.h>

void display_numbers(const int *numbers, int size)
{
    const int *end = numbers + size;

    for (const int *current = numbers; current < end; current++)
    {
        printf("%d\n", *current);
    }
}

int main(void)
{
    int values[] = {10, 20, 30, 40};
    int size = (int)(sizeof(values) / sizeof(values[0]));

    display_numbers(values, size);

    return 0;
}
