#include <stdint.h>
#include <stdio.h>

static void encode_u32_le(uint32_t value, unsigned char bytes[4])
{
    bytes[0] = (unsigned char)(value);
    bytes[1] = (unsigned char)(value >> 8);
    bytes[2] = (unsigned char)(value >> 16);
    bytes[3] = (unsigned char)(value >> 24);
}

static uint32_t decode_u32_le(const unsigned char bytes[4])
{
    return (uint32_t)bytes[0]
         | ((uint32_t)bytes[1] << 8)
         | ((uint32_t)bytes[2] << 16)
         | ((uint32_t)bytes[3] << 24);
}

int main(void)
{
    uint32_t original = UINT32_C(0x12345678);
    unsigned char bytes[4];

    encode_u32_le(original, bytes);

    FILE *file = fopen("portable_u32.dat", "wb");
    if (file == NULL) {
        perror("fopen for writing");
        return 1;
    }

    if (fwrite(bytes, 1, sizeof bytes, file) != sizeof bytes) {
        fprintf(stderr, "Could not write encoded value.\n");
        fclose(file);
        return 1;
    }

    if (fclose(file) == EOF) {
        perror("fclose after writing");
        return 1;
    }

    unsigned char loaded[4];
    file = fopen("portable_u32.dat", "rb");
    if (file == NULL) {
        perror("fopen for reading");
        return 1;
    }

    if (fread(loaded, 1, sizeof loaded, file) != sizeof loaded) {
        fprintf(stderr, "Could not read complete encoded value.\n");
        fclose(file);
        return 1;
    }

    if (fclose(file) == EOF) {
        perror("fclose after reading");
        return 1;
    }

    uint32_t recovered = decode_u32_le(loaded);

    printf("Original:  0x%08X\n", (unsigned int)original);
    printf("Recovered: 0x%08X\n", (unsigned int)recovered);
    return recovered == original ? 0 : 1;
}
