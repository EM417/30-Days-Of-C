#include <stdio.h>

int main(void)
{
    FILE *file = fopen("products.txt", "r");

    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    int id;
    char name[50];
    int quantity;
    int fields;

    while ((fields = fscanf(file, "%d %49s %d",
                            &id, name, &quantity)) == 3) {
        printf("ID: %d | Name: %s | Quantity: %d\n",
               id, name, quantity);
    }

    if (fields != EOF || ferror(file)) {
        fprintf(stderr, "Invalid record or read error.\n");
        fclose(file);
        return 1;
    }

    if (fclose(file) == EOF) {
        perror("fclose");
        return 1;
    }

    return 0;
}
