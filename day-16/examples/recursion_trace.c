#include <stdio.h>

void trace(int number)
{
    if (number == 0)
    {
        printf("Reached the base case.\\n");
        return;
    }

    printf("Entering trace(%d)\\n", number);
    trace(number - 1);
    printf("Returning from trace(%d)\\n", number);
}

int main(void)
{
    trace(3);
    return 0;
}
