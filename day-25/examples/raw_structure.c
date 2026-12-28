#include <stdio.h>

typedef struct {
    int id;
    int quantity;
    double price;
    char name[50];
} Product;

int main(void)
{
    Product original = {101, 12, 24.50, "Keyboard"};
    Product recovered = {0};

    FILE *file = fopen("raw_product.dat", "wb");
    if (file == NULL) {
        perror("fopen for writing");
        return 1;
    }

    if (fwrite(&original, sizeof original, 1, file) != 1) {
        fprintf(stderr, "Could not write structure.\n");
        fclose(file);
        return 1;
    }

    if (fclose(file) == EOF) {
        perror("fclose");
        return 1;
    }

    file = fopen("raw_product.dat", "rb");
    if (file == NULL) {
        perror("fopen for reading");
        return 1;
    }

    if (fread(&recovered, sizeof recovered, 1, file) != 1) {
        fprintf(stderr, "Could not read structure.\n");
        fclose(file);
        return 1;
    }

    printf("%d %s %d %.2f\n", recovered.id, recovered.name,
           recovered.quantity, recovered.price);

    if (fclose(file) == EOF) {
        perror("fclose");
        return 1;
    }

    /*
     * This is a same-program, same-platform demonstration.
     * It is not a portable file format: padding, member
     * representations, and structure layout may differ.
     */
    return 0;
}
