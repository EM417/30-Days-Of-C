#include <stdio.h>

void selection_sort(int array[], int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        int minimum_index = i;

        for (int j = i + 1; j < size; j++)
        {
            if (array[j] < array[minimum_index])
            {
                minimum_index = j;
            }
        }

        int temporary = array[i];
        array[i] = array[minimum_index];
        array[minimum_index] = temporary;
    }
}

int main(void)
{
    int values[] = {45, 12, 80, 23, 9};
    int size = (int)(sizeof(values) / sizeof(values[0]));

    selection_sort(values, size);

    printf("Sorted values: ");

    for (int i = 0; i < size; i++)
    {
        printf("%d ", values[i]);
    }

    printf("\n");

    return 0;
}
