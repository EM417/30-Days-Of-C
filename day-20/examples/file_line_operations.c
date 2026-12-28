#include <stdio.h>

int main(void)
{
    FILE *file = fopen("notes.txt", "w");

    if (file == NULL) {
        perror("fopen for writing");
        return 1;
    }

    if (fputs("Learning file handling in C.\n", file) == EOF ||
        fputs("Reading and writing complete lines.\n", file) == EOF ||
        fputc('!', file) == EOF ||
        fputc('\n', file) == EOF) {
        perror("writing notes");
        fclose(file);
        return 1;
    }

    if (fclose(file) == EOF) {
        perror("fclose after writing");
        return 1;
    }

    file = fopen("notes.txt", "r");
    if (file == NULL) {
        perror("fopen for reading");
        return 1;
    }

    char line[100];
    while (fgets(line, sizeof line, file) != NULL) {
        printf("%s", line);
    }

    if (ferror(file)) {
        perror("reading notes");
        fclose(file);
        return 1;
    }

    if (fclose(file) == EOF) {
        perror("fclose after reading");
        return 1;
    }

    return 0;
}
