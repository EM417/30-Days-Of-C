#include <stdio.h>

int main(void)
{
    FILE *file = fopen("products.txt", "w");

    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    if (fprintf(file, "101 Laptop 15\n") < 0 ||
        fprintf(file, "102 Keyboard 30\n") < 0) {
        perror("fprintf");
        fclose(file);
        return 1;
    }

    if (fclose(file) == EOF) {
        perror("fclose");
        return 1;
    }

    return 0;
}
