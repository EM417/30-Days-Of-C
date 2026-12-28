#include <stdio.h>
#include <stddef.h>

int main(void)
{
    int numbers[] = {10, 20, 30, 40, 50};

    int *first = &numbers[0];
    int *last = &numbers[4];

    ptrdiff_t distance = last - first;

    printf("Distance: %td elements\n", distance);

    return 0;
}
