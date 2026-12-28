#include <limits.h>
#include <stdio.h>

int main(void)
{
    volatile int value = INT_MAX;

    /* Deliberate defect: signed integer overflow is undefined behaviour. */
    value = value + 1;

    printf("%d\n", value);
    return 0;
}
