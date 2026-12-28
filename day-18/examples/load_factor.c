#include <stdio.h>

int main(void)
{
    const double records = 7.0;
    const double buckets = 10.0;
    printf("Load factor: %.2f\n", records / buckets);
    return 0;
}
