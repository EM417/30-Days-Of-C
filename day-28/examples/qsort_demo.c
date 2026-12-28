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
    int values[] = {50, 10, 40, 20, 30};
    size_t count = sizeof values / sizeof values[0];

    qsort(values, count, sizeof values[0], compare_integers);

    for (size_t i = 0; i < count; ++i) {
        printf("%d ", values[i]);
    }
    puts("");

    return 0;
}
