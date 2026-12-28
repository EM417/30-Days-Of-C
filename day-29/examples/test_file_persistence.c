#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    const char *filename = "day29_test_data.txt";
    const int expected = 427;
    int actual = 0;

    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("fopen for writing");
        return 1;
    }

    if (fprintf(file, "%d\n", expected) < 0) {
        perror("fprintf");
        fclose(file);
        return 1;
    }

    if (fclose(file) != 0) {
        perror("fclose after writing");
        return 1;
    }

    file = fopen(filename, "r");
    if (file == NULL) {
        perror("fopen for reading");
        return 1;
    }

    if (fscanf(file, "%d", &actual) != 1) {
        fprintf(stderr, "Could not read the expected integer.\n");
        fclose(file);
        return 1;
    }

    if (fclose(file) != 0) {
        perror("fclose after reading");
        return 1;
    }

    if (actual != expected) {
        fprintf(stderr, "Persistence test failed.\n");
        remove(filename);
        return 1;
    }

    puts("Persistence test passed.");
    if (remove(filename) != 0) {
        perror("remove test file");
        return 1;
    }

    return 0;
}
