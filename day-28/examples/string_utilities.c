#include <stdio.h>
#include <string.h>

int main(void)
{
    char product[50] = "Laptop";
    const char suffix[] = " Computer";

    if (strlen(product) + strlen(suffix) + 1 > sizeof product) {
        fprintf(stderr, "Destination buffer is too small.\n");
        return 1;
    }

    strcat(product, suffix);

    printf("Product: %s\n", product);
    printf("Length: %zu\n", strlen(product));

    if (strcmp(product, "Laptop Computer") == 0) {
        puts("Product name matched.");
    }

    if (strstr(product, "Computer") != NULL) {
        puts("The name contains Computer.");
    }

    return 0;
}
