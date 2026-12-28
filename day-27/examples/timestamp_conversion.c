#include <stdio.h>
#include <time.h>

int main(void)
{
    time_t now = time(NULL);
    struct tm *local_result;
    struct tm local_copy;

    if (now == (time_t)-1) {
        fprintf(stderr, "Unable to obtain current time.\n");
        return 1;
    }

    local_result = localtime(&now);
    if (local_result == NULL) {
        fprintf(stderr, "Unable to convert timestamp to local time.\n");
        return 1;
    }

    /* Copy the structure before another time conversion can overwrite it. */
    local_copy = *local_result;

    printf("Year: %d\n", local_copy.tm_year + 1900);
    printf("Month: %d\n", local_copy.tm_mon + 1);
    printf("Day: %d\n", local_copy.tm_mday);
    printf("Hour: %d\n", local_copy.tm_hour);
    printf("Minute: %d\n", local_copy.tm_min);
    printf("Second: %d\n", local_copy.tm_sec);

    return 0;
}
