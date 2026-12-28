#include <stdio.h>

static int is_valid_quantity(int quantity)
{
    return quantity >= 0 && quantity <= 10000;
}

struct TestCase {
    int input;
    int expected;
};

int main(void)
{
    const struct TestCase tests[] = {
        {150, 1},
        {0, 1},
        {10000, 1},
        {-5, 0},
        {10001, 0}
    };
    const size_t count = sizeof tests / sizeof tests[0];
    size_t failures = 0;

    for (size_t i = 0; i < count; ++i) {
        int actual = is_valid_quantity(tests[i].input);

        if (actual != tests[i].expected) {
            printf("FAIL: input %d, expected %d, got %d\n",
                   tests[i].input, tests[i].expected, actual);
            ++failures;
        } else {
            printf("PASS: input %d\n", tests[i].input);
        }
    }

    printf("%zu test(s), %zu failure(s)\n", count, failures);
    return failures == 0 ? 0 : 1;
}
