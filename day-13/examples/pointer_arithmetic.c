#include <stdio.h>

int main(void)
{
    int values[] = {10, 20, 30, 40, 50};
    int *ptr = values;

    for (int offset = 0; offset < 5; offset++)
    {
        printf("Offset %d: value = %d\n", offset, *(ptr + offset));
    }

    return 0;
}
