/*
 * Demonstration of a memory leak.
 * This program is intentionally incorrect.
 * Do not use this pattern in application code.
 */
#include <stdlib.h>

int main(void)
{
    int *numbers = malloc(5 * sizeof *numbers);

    if (numbers == NULL)
    {
        return 1;
    }

    /* The first allocation is lost when this overwrites numbers. */
    numbers = malloc(10 * sizeof *numbers);

    if (numbers == NULL)
    {
        return 1;
    }

    free(numbers);
    return 0;
}
