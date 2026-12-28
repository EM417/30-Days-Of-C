#include <stdio.h>

int main(void)
{
    FILE *file = fopen("missing-file.txt", "r");

    if (file == NULL) {
        perror("Could not open missing-file.txt");
        return 1;
    }

    int character;
    while ((character = fgetc(file)) != EOF) {
        putchar(character);
    }

    if (ferror(file)) {
        perror("Error while reading file");
        fclose(file);
        return 1;
    }

    if (fclose(file) == EOF) {
        perror("fclose");
        return 1;
    }

    return 0;
}
