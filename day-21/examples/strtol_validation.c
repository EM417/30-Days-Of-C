#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static int read_integer(const char *prompt, int *result)
{
    char line[128];
    char *end;
    long value;

    if (prompt == NULL || result == NULL) {
        return 0;
    }

    printf("%s", prompt);

    if (fgets(line, sizeof line, stdin) == NULL) {
        if (ferror(stdin)) {
            perror("fgets");
        }
        return 0;
    }

    /* Reject a line that did not fit in the buffer. */
    char *newline = line;
    while (*newline != '\0' && *newline != '\n') {
        newline++;
    }

    if (*newline != '\n' && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard the rest of the overlong line. */
        }
        fprintf(stderr, "Input line is too long.\n");
        return 0;
    }

    errno = 0;
    value = strtol(line, &end, 10);

    if (end == line) {
        fprintf(stderr, "No integer was entered.\n");
        return 0;
    }

    if (errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        fprintf(stderr, "Integer is outside the supported range.\n");
        return 0;
    }

    while (isspace((unsigned char)*end)) {
        end++;
    }

    if (*end != '\0') {
        fprintf(stderr, "Unexpected characters after the integer.\n");
        return 0;
    }

    *result = (int)value;
    return 1;
}

int main(void)
{
    int quantity;

    if (!read_integer("Enter quantity: ", &quantity)) {
        return 1;
    }

    if (quantity < 0) {
        fprintf(stderr, "Quantity cannot be negative.\n");
        return 1;
    }

    printf("Accepted quantity: %d\n", quantity);
    return 0;
}
