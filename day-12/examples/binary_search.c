#include <stdio.h>

int binary_search(const int array[], int size, int target)
{
    int low = 0;
    int high = size - 1;

    while (low <= high)
    {
        int middle = low + (high - low) / 2;

        if (array[middle] == target)
        {
            return middle;
        }
        else if (target < array[middle])
        {
            high = middle - 1;
        }
        else
        {
            low = middle + 1;
        }
    }

    return -1;
}

int main(void)
{
    int values[] = {1001, 1002, 1004, 1005, 1008, 1010, 1012};
    int size = (int)(sizeof(values) / sizeof(values[0]));
    int target;

    printf("Enter an ID to search: ");

    if (scanf("%d", &target) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    int result = binary_search(values, size, target);

    if (result >= 0)
    {
        printf("Found at index %d.\n", result);
    }
    else
    {
        printf("Value not found.\n");
    }

    return 0;
}
