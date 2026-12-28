#include <stdio.h>
#include <time.h>

int main(void)
{
    time_t now = time(NULL);

    if (now == (time_t)-1) {
        fprintf(stderr, "Unable to obtain the current time.\n");
        return 1;
    }

    printf("Current calendar-time value obtained successfully.\n");
    printf("Its exact representation is implementation-defined.\n");
    return 0;
}
