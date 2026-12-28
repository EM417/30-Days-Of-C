#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint32_t value = UINT32_C(0x12345678);
    const unsigned char *bytes = (const unsigned char *)&value;

    printf("Value: 0x%08X\n", (unsigned int)value);
    printf("Native byte order:");
    for (size_t i = 0; i < sizeof value; i++) {
        printf(" %02X", (unsigned int)bytes[i]);
    }
    putchar('\n');

    puts("The displayed byte sequence depends on the host's byte order.");
    return 0;
}
