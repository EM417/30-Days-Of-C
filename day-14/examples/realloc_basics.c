#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *numbers = malloc(3 * sizeof(int));

    if (numbers == NULL)
    {
        return 1;
    }

    numbers[0] = 10;
    numbers[1] = 20;
    numbers[2] = 30;

    int *temporary = realloc(numbers, 5 * sizeof(int));

    if (temporary == NULL)
    {
        free(numbers);
        return 1;
    }

    numbers = temporary;

    numbers[3] = 40;
    numbers[4] = 50;

    for (int i = 0; i < 5; i++)
    {
        printf("%d\n", numbers[i]);
    }

    free(numbers);
    numbers = NULL;

    return 0;
}
