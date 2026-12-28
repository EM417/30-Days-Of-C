#include <stdio.h>

int linear_search(const int values[], int count, int target,
                  int *comparisons)
{
    *comparisons = 0;

    for (int i = 0; i < count; i++) {
        (*comparisons)++;

        if (values[i] == target) {
            return i;
        }
    }

    return -1;
}

int main(void)
{
    const int values[] = {12, 24, 36, 48, 60, 72};
    const int count = (int)(sizeof values / sizeof values[0]);
    int comparisons = 0;

    int index = linear_search(values, count, 60, &comparisons);

    printf("Index: %d\n", index);
    printf("Comparisons: %d\n", comparisons);
    return 0;
}
