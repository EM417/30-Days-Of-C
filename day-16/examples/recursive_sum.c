#include <stdio.h>

int sum_numbers(int number)
{
    if (number == 0)
    {
        return 0;
    }

    return number + sum_numbers(number - 1);
}

int main(void)
{
    printf("Sum: %d\\n", sum_numbers(5));
    return 0;
}
