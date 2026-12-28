#include <stdio.h>

int main(void)
{
    int value = 1024;
    int steps = 0;

    while (value > 1) {
        value /= 2;
        steps++;
    }

    printf("Halving steps: %d\n", steps);
    return 0;
}
