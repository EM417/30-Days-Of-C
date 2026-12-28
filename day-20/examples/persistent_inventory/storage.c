#include <stdio.h>
#include "storage.h"

int save_products(const char *filename,
                  const struct Product products[],
                  int count)
{
    if (filename == NULL || products == NULL || count < 0) {
        return 0;
    }

    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Could not open inventory for writing");
        return 0;
    }

    for (int i = 0; i < count; i++) {
        if (!is_valid_product(&products[i])) {
            fprintf(stderr, "Invalid product at index %d.\n", i);
            fclose(file);
            return 0;
        }

        /* This introductory text format uses one-word names. */
        for (const char *p = products[i].name; *p != '\0'; p++) {
            if (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') {
                fprintf(stderr, "Product names must not contain whitespace.\n");
                fclose(file);
                return 0;
            }
        }

        if (fprintf(file, "%d %d %s\n",
                    products[i].id,
                    products[i].quantity,
                    products[i].name) < 0) {
            perror("Could not write inventory record");
            fclose(file);
            return 0;
        }
    }

    if (fclose(file) == EOF) {
        perror("Could not close inventory after writing");
        return 0;
    }

    return 1;
}

int load_products(const char *filename,
                  struct Product products[],
                  int capacity)
{
    if (filename == NULL || products == NULL || capacity < 0) {
        return -1;
    }

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open inventory for reading");
        return -1;
    }

    int count = 0;
    int status = 0;

    for (;;) {
        struct Product product;
        int fields = fscanf(file, "%d %d %49s",
                            &product.id,
                            &product.quantity,
                            product.name);

        if (fields == EOF) {
            if (ferror(file)) {
                perror("Could not read inventory");
                status = -1;
            }
            break;
        }

        if (fields != 3 || !is_valid_product(&product)) {
            fprintf(stderr, "Malformed or invalid inventory record.\n");
            status = -1;
            break;
        }

        if (count >= capacity) {
            fprintf(stderr, "Inventory capacity exceeded.\n");
            status = -1;
            break;
        }

        products[count++] = product;
    }

    if (fclose(file) == EOF) {
        perror("Could not close inventory after reading");
        status = -1;
    }

    return status == 0 ? count : -1;
}
