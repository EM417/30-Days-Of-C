#include <stdio.h>
#include <ctype.h>

int main(void)
{
    const char code[] = "AB12x";
    int valid = 1;

    for (size_t i = 0; code[i] != '\0'; ++i) {
        unsigned char character = (unsigned char)code[i];

        if (!isalnum(character)) {
            valid = 0;
            break;
        }
    }

    printf("Product code: %s\n", code);
    puts(valid ? "Code contains only letters and digits."
               : "Code contains an invalid character.");

    printf("Uppercase conversion: %c\n",
           toupper((unsigned char)'x'));

    return 0;
}
