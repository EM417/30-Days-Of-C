#include <stdio.h>

int linear_search(const int array[], int size, int target)
{
    for (int i = 0; i < size; i++)
    {
        if (array[i] == target)
        {
            return i;
        }
    }

    return -1;
}

int main(void)
{
    int values[] = {1005, 1002, 1008, 1001, 1004};
    int size = (int)(sizeof(values) / sizeof(values[0]));
    int target;

    printf("Enter an ID to search: ");

    if (scanf("%d", &target) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    int result = linear_search(values, size, target);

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
