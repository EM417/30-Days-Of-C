#include <stdio.h>

static void bubble_sort(int values[], int count)
{
    for (int i = 0; i < count - 1; i++) {
        int swapped = 0;

        for (int j = 0; j < count - 1 - i; j++) {
            if (values[j] > values[j + 1]) {
                int temporary = values[j];
                values[j] = values[j + 1];
                values[j + 1] = temporary;
                swapped = 1;
            }
        }

        if (!swapped) {
            break;
        }
    }
}

static void selection_sort(int values[], int count)
{
    for (int i = 0; i < count - 1; i++) {
        int minimum = i;

        for (int j = i + 1; j < count; j++) {
            if (values[j] < values[minimum]) {
                minimum = j;
            }
        }

        if (minimum != i) {
            int temporary = values[i];
            values[i] = values[minimum];
            values[minimum] = temporary;
        }
    }
}

static void print_values(const int values[], int count)
{
    for (int i = 0; i < count; i++) {
        printf("%d ", values[i]);
    }
    putchar('\n');
}

int main(void)
{
    int first[] = {42, 12, 30, 8, 24};
    int second[] = {42, 12, 30, 8, 24};
    const int count = 5;

    bubble_sort(first, count);
    selection_sort(second, count);

    printf("Bubble sort: ");
    print_values(first, count);

    printf("Selection sort: ");
    print_values(second, count);

    return 0;
}
