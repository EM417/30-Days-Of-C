#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 5

struct Node { int key; struct Node *next; };

static void clear(struct Node *table[])
{
    for (size_t b = 0; b < TABLE_SIZE; ++b) {
        while (table[b] != NULL) {
            struct Node *old = table[b];
            table[b] = old->next;
            free(old);
        }
    }
}

int main(void)
{
    struct Node *table[TABLE_SIZE] = {NULL};
    const int keys[] = {6, 11}; /* Both map to bucket 1. */

    for (size_t i = 0; i < sizeof keys / sizeof keys[0]; ++i) {
        size_t bucket = (size_t)keys[i] % TABLE_SIZE;
        struct Node *node = malloc(sizeof *node);
        if (node == NULL) {
            clear(table);
            fputs("Allocation failed.\n", stderr);
            return 1;
        }
        node->key = keys[i];
        node->next = table[bucket];
        table[bucket] = node;
    }

    for (size_t b = 0; b < TABLE_SIZE; ++b) {
        printf("Bucket %zu:", b);
        for (struct Node *p = table[b]; p != NULL; p = p->next) {
            printf(" %d", p->key);
        }
        putchar('\n');
    }
    clear(table);
    return 0;
}
