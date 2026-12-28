#include <stdio.h>

typedef struct {
    int id;
    int quantity;
} LocalRecord;

int main(void)
{
    const LocalRecord records[] = {
        {101, 12}, {102, 8}, {103, 20}, {104, 5}
    };

    FILE *file = fopen("records.dat", "wb");
    if (file == NULL) {
        perror("fopen for writing");
        return 1;
    }

    if (fwrite(records, sizeof records[0], 4, file) != 4) {
        fprintf(stderr, "Could not write all records.\n");
        fclose(file);
        return 1;
    }

    if (fclose(file) == EOF) {
        perror("fclose");
        return 1;
    }

    file = fopen("records.dat", "rb");
    if (file == NULL) {
        perror("fopen for reading");
        return 1;
    }

    long offset = (long)(2 * sizeof(LocalRecord));
    if (fseek(file, offset, SEEK_SET) != 0) {
        perror("fseek");
        fclose(file);
        return 1;
    }

    long position = ftell(file);
    if (position == -1L) {
        perror("ftell");
        fclose(file);
        return 1;
    }

    LocalRecord record;
    if (fread(&record, sizeof record, 1, file) != 1) {
        fprintf(stderr, "Could not read selected record.\n");
        fclose(file);
        return 1;
    }

    printf("Position: %ld\n", position);
    printf("ID: %d, quantity: %d\n", record.id, record.quantity);

    if (fclose(file) == EOF) {
        perror("fclose");
        return 1;
    }

    return 0;
}
