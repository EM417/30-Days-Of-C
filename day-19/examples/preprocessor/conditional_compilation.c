#include <stdio.h>

/* Uncomment this line to enable the diagnostic message. */
/* #define DEBUG_MODE */

int main(void)
{
#ifdef DEBUG_MODE
    puts("Debug mode is enabled.");
#endif

    puts("Program is running.");
    return 0;
}
