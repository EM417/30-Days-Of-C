#include <stdlib.h>

int main(void)
{
    int *value = malloc(sizeof *value);
    if (value == NULL)
    {
        return 1;
    }

    *value = 42;
    free(value);

    /* Deliberate defect: access after the allocation was freed. */
    return *value;
}
