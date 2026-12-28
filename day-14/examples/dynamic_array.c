#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(void)
{
    size_t count;

    printf("How many numbers? ");

    if (scanf("%zu", &count) != 1 || count == 0)
    {
        printf("Invalid count.\n");
        return 1;
    }

    if (count > SIZE_MAX / sizeof(int))
    {
        printf("Requested array is too large.\n");
        return 1;
    }

    int *numbers = malloc(count * sizeof(int));

    if (numbers == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    for (size_t i = 0; i < count; i++)
    {
        printf("Enter number %zu: ", i + 1);

        if (scanf("%d", &numbers[i]) != 1)
        {
            printf("Invalid number.\n");
            free(numbers);
            return 1;
        }
    }

    printf("\nStored numbers:\n");

    for (size_t i = 0; i < count; i++)
    {
        printf("%d\n", numbers[i]);
    }

    free(numbers);
    numbers = NULL;

    return 0;
}
