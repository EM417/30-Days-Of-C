#include <stdio.h>
#include <time.h>

int main(void)
{
    time_t start = time(NULL);
    time_t finish;
    double elapsed;

    if (start == (time_t)-1) {
        fprintf(stderr, "Unable to obtain start time.\n");
        return 1;
    }

    printf("Press Enter after waiting for a short period...");
    (void)getchar();

    finish = time(NULL);
    if (finish == (time_t)-1) {
        fprintf(stderr, "Unable to obtain finish time.\n");
        return 1;
    }

    elapsed = difftime(finish, start);
    printf("Elapsed calendar time: %.0f seconds\n", elapsed);
    return 0;
}
