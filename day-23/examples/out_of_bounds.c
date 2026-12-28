#include <stdlib.h>

int main(void)
{
    int *numbers = malloc(5 * sizeof *numbers);
    if (numbers == NULL)
    {
        return 1;
    }

    /* Deliberate defect: valid indexes are 0 through 4. */
    numbers[5] = 100;

    free(numbers);
    return 0;
}
