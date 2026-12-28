#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

int main(void)
{
    const char input[] = "125";
    char *end;
    long value;

    errno = 0;
    value = strtol(input, &end, 10);

    if (end == input || *end != '\0' || errno == ERANGE ||
        value < INT_MIN || value > INT_MAX) {
        fprintf(stderr, "Invalid integer input.\n");
        return 1;
    }

    printf("Converted value: %ld\n", value);
    return 0;
}
