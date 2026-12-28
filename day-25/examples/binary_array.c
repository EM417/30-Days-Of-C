#include <stdio.h>

int main(void)
{
    const int values[] = {10, 20, 30, 40, 50};
    int recovered[5] = {0};

    FILE *file = fopen("values.dat", "wb");
    if (file == NULL) {
        perror("fopen for writing");
        return 1;
    }

    size_t written = fwrite(values, sizeof values[0], 5, file);
    if (written != 5) {
        fprintf(stderr, "Incomplete write.\n");
        fclose(file);
        return 1;
    }

    if (fclose(file) == EOF) {
        perror("fclose after writing");
        return 1;
    }

    file = fopen("values.dat", "rb");
    if (file == NULL) {
        perror("fopen for reading");
        return 1;
    }

    size_t received = fread(recovered, sizeof recovered[0], 5, file);
    if (received != 5) {
        fprintf(stderr, "Expected five complete values, received %zu.\n",
                received);
        fclose(file);
        return 1;
    }

    for (size_t i = 0; i < 5; i++) {
        printf("%d\n", recovered[i]);
    }

    if (fclose(file) == EOF) {
        perror("fclose after reading");
        return 1;
    }

    return 0;
}
