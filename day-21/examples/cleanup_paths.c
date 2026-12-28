#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    FILE *file = NULL;
    char *buffer = NULL;
    int exit_status = EXIT_FAILURE;

    file = fopen("inventory.txt", "r");
    if (file == NULL) {
        perror("fopen");
        goto cleanup;
    }

    buffer = malloc(256);
    if (buffer == NULL) {
        fprintf(stderr, "Could not allocate input buffer.\n");
        goto cleanup;
    }

    if (fgets(buffer, 256, file) == NULL) {
        if (ferror(file)) {
            perror("fgets");
        } else {
            fprintf(stderr, "The file is empty.\n");
        }
        goto cleanup;
    }

    printf("First line: %s", buffer);
    exit_status = EXIT_SUCCESS;

cleanup:
    free(buffer);

    if (file != NULL && fclose(file) == EOF) {
        perror("fclose");
        exit_status = EXIT_FAILURE;
    }

    return exit_status;
}
