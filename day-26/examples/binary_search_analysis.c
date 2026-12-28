#include <stdio.h>

int binary_search(const int values[], int count, int target,
                  int *comparisons)
{
    int low = 0;
    int high = count - 1;

    *comparisons = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        (*comparisons)++;

        if (values[mid] == target) {
            return mid;
        }

        if (values[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return -1;
}

int main(void)
{
    const int values[] = {12, 24, 36, 48, 60, 72, 84, 96};
    const int count = (int)(sizeof values / sizeof values[0]);
    int comparisons = 0;

    int index = binary_search(values, count, 84, &comparisons);

    printf("Index: %d\n", index);
    printf("Comparisons: %d\n", comparisons);
    return 0;
}
