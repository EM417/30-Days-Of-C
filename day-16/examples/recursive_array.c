#include <stdio.h>
#include <stddef.h>

int sum_array(const int values[], size_t count)
{
    if (count == 0)
    {
        return 0;
    }

    return values[count - 1] + sum_array(values, count - 1);
}

int main(void)
{
    int quantities[] = {10, 20, 30, 40, 50};
    size_t count = sizeof quantities / sizeof quantities[0];

    printf("Total: %d\\n", sum_array(quantities, count));
    return 0;
}
