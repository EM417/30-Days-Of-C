#include <stdio.h>

int main(void)
{
    int numbers[] = {10, 20, 30, 40, 50};
    size_t count = sizeof(numbers) / sizeof(numbers[0]);

    const int *end = numbers + count;

    for (const int *current = numbers; current < end; current++)
    {
        printf("%d\n", *current);
    }

    return 0;
}
