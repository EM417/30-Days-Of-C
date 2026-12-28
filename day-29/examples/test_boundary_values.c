#include <stdio.h>
#include <stddef.h>

static int is_valid_quantity(int quantity)
{
    return quantity >= 0 && quantity <= 10000;
}

int main(void)
{
    const int inputs[] = {-1, 0, 1, 9999, 10000, 10001};
    const int expected[] = {0, 1, 1, 1, 1, 0};
    size_t failures = 0;

    for (size_t i = 0; i < sizeof inputs / sizeof inputs[0]; ++i) {
        int actual = is_valid_quantity(inputs[i]);

        if (actual != expected[i]) {
            printf("FAIL at index %zu\n", i);
            ++failures;
        }
    }

    printf("Boundary test failures: %zu\n", failures);
    return failures == 0 ? 0 : 1;
}
