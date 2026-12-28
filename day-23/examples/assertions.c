#include <assert.h>
#include <stdio.h>

int calculate_remaining(int available, int sold)
{
    assert(available >= 0);
    assert(sold >= 0);
    assert(sold <= available);

    return available - sold;
}

int main(void)
{
    printf("Remaining: %d\n", calculate_remaining(20, 5));
    return 0;
}
