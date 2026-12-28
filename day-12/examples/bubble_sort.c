#include <stdio.h>

void bubble_sort(int array[], int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        int swapped = 0;

        for (int j = 0; j < size - 1 - i; j++)
        {
            if (array[j] > array[j + 1])
            {
                int temporary = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temporary;
                swapped = 1;
            }
        }

        if (!swapped)
        {
            break;
        }
    }
}

int main(void)
{
    int values[] = {45, 12, 80, 23, 9};
    int size = (int)(sizeof(values) / sizeof(values[0]));

    bubble_sort(values, size);

    printf("Sorted values: ");

    for (int i = 0; i < size; i++)
    {
        printf("%d ", values[i]);
    }

    printf("\n");

    return 0;
}
