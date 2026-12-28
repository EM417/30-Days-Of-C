#include <stdio.h>
#include <time.h>

int main(void)
{
    time_t now = time(NULL);
    struct tm *result;
    struct tm local_copy;
    char buffer[100];
    size_t written;

    if (now == (time_t)-1) {
        fprintf(stderr, "Unable to obtain current time.\n");
        return 1;
    }

    result = localtime(&now);
    if (result == NULL) {
        fprintf(stderr, "Unable to convert current time.\n");
        return 1;
    }

    local_copy = *result;
    written = strftime(buffer, sizeof buffer, "%A, %d %B %Y %H:%M:%S",
                       &local_copy);

    if (written == 0) {
        fprintf(stderr, "Date formatting failed or output buffer was too small.\n");
        return 1;
    }

    printf("%s\n", buffer);
    return 0;
}
