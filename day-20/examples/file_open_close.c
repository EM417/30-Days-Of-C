#include <stdio.h>

int main(void)
{
    FILE *file = fopen("products.txt", "w");

    if (file == NULL) {
        perror("Could not open products.txt");
        return 1;
    }

    puts("File opened successfully.");

    if (fclose(file) == EOF) {
        perror("Could not close products.txt");
        return 1;
    }

    puts("File closed successfully.");
    return 0;
}
