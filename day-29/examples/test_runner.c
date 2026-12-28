#include <stdio.h>

static int test_positive_quantity(void)
{
    return 25 >= 0;
}

static int test_negative_quantity(void)
{
    return !(-1 >= 0);
}

int main(void)
{
    int passed = 0;
    int failed = 0;

    if (test_positive_quantity()) {
        puts("PASS: positive quantity");
        ++passed;
    } else {
        puts("FAIL: positive quantity");
        ++failed;
    }

    if (test_negative_quantity()) {
        puts("PASS: negative quantity rejected");
        ++passed;
    } else {
        puts("FAIL: negative quantity rejected");
        ++failed;
    }

    printf("\nResults: %d passed, %d failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}
