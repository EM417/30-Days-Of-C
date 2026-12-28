#include <stdio.h>

unsigned long long factorial(unsigned int number)
{
    if (number == 0)
    {
        return 1;
    }

    return number * factorial(number - 1);
}

int main(void)
{
    printf("Factorial: %llu\\n", factorial(5));
    return 0;
}
