#include <stdio.h>

int calculate_remaining(int available, int sold)
{
    /* Deliberate logical error: this should subtract sold. */
    return available + sold;
}

int main(void)
{
    int available = 20;
    int sold = 5;

    printf("Remaining: %d\n", calculate_remaining(available, sold));
    return 0;
}
