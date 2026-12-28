#include <assert.h>
#include <stdio.h>

static int is_valid_quantity(int quantity)
{
    return quantity >= 0 && quantity <= 10000;
}

int main(void)
{
    assert(is_valid_quantity(0));
    assert(is_valid_quantity(150));
    assert(is_valid_quantity(10000));
    assert(!is_valid_quantity(-1));
    assert(!is_valid_quantity(10001));

    puts("All assertions passed.");
    return 0;
}
