#include <stdio.h>

int main(void)
{
    FILE *file = fopen("products.txt", "a");

    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    if (fprintf(file, "103 Mouse 45\n") < 0) {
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
