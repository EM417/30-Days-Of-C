#include <errno.h>
#include <stdio.h>

int main(void)
{
    FILE *file = fopen("missing_inventory_file.txt", "r");

    if (file == NULL) {
        perror("Could not open inventory file");
        fprintf(stderr, "errno value: %d\n", errno);
        return 1;
    }

    if (fclose(file) == EOF) {
        perror("Could not close inventory file");
        return 1;
    }

    return 0;
}
