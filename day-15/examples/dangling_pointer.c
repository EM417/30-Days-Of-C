/*
 * Demonstrates how a pointer can become dangling.
 * The invalid pointer is not dereferenced.
 */
#include <stdlib.h>

int main(void)
{
    int *number = malloc(sizeof *number);

    if (number == NULL)
    {
        return 1;
    }

    *number = 100;
    free(number);

    /* number is now dangling: do not dereference it. */
    number = NULL;

    return 0;
}
