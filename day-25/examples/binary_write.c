#include <stdio.h>

int main(void)
{
    int quantity = 25;
    FILE *file = fopen("quantity.dat", "wb");

    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    size_t written = fwrite(&quantity, sizeof quantity, 1, file);
    if (written != 1) {
        fprintf(stderr, "Could not write complete quantity.\n");
        fclose(file);
        return 1;
    }

    if (fclose(file) == EOF) {
        perror("fclose");
        return 1;
    }

    puts("Quantity written.");
    return 0;
}
