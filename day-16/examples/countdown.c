#include <stdio.h>

void countdown(int number)
{
    if (number == 0)
    {
        return;
    }

    printf("%d\\n", number);
    countdown(number - 1);
}

int main(void)
{
    countdown(5);
    return 0;
}
