#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(void)
{
    size_t count = 100;

    if (count > SIZE_MAX / sizeof(int)) {
        fprintf(stderr, "Requested allocation is too large.\n");
        return 1;
    }

    int *numbers = malloc(count * sizeof *numbers);

    if (numbers == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    for (size_t i = 0; i < count; ++i) {
        numbers[i] = (int)i;
    }

    printf("Last value: %d\n", numbers[count - 1]);

    free(numbers);
    numbers = NULL;

    return 0;
}
