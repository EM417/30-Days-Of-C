#include <stdio.h>

int main(void)
{
    int quantity = 0;
    FILE *file = fopen("quantity.dat", "rb");

    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    size_t received = fread(&quantity, sizeof quantity, 1, file);
    if (received != 1) {
        if (ferror(file)) {
            perror("fread");
        } else {
            fprintf(stderr, "File does not contain a complete integer.\n");
        }
        fclose(file);
        return 1;
    }

    printf("Quantity: %d\n", quantity);

    if (fclose(file) == EOF) {
        perror("fclose");
        return 1;
    }

    return 0;
}
