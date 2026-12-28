#include <stdio.h>
#include <stdlib.h>

static int compare_integers(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

int main(void)
{
    int values[] = {10, 20, 30, 40, 50};
    int target = 30;
    size_t count = sizeof values / sizeof values[0];

    int *result = bsearch(&target, values, count,
                          sizeof values[0], compare_integers);

    if (result != NULL) {
        printf("Found: %d\n", *result);
    } else {
        puts("Value not found.");
    }

    return 0;
}
