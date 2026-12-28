#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 10
struct Node { int key; struct Node *next; };

static int delete_key(struct Node *table[], int key)
{
    size_t bucket = (size_t)key % TABLE_SIZE;
    struct Node **link = &table[bucket];
    while (*link != NULL) {
        if ((*link)->key == key) {
            struct Node *removed = *link;
            *link = removed->next;
            free(removed);
            return 1;
        }
        link = &(*link)->next;
    }
    return 0;
}

int main(void)
{
    struct Node *table[TABLE_SIZE] = {NULL};
    const int keys[] = {104, 114};
    for (size_t i = 0; i < sizeof keys / sizeof keys[0]; ++i) {
        struct Node *node = malloc(sizeof *node);
        if (node == NULL) {
            for (size_t b = 0; b < TABLE_SIZE; ++b)
                while (table[b] != NULL) {
                    struct Node *old = table[b];
                    table[b] = old->next;
                    free(old);
                }
            return 1;
        }
        node->key = keys[i];
        size_t bucket = (size_t)node->key % TABLE_SIZE;
        node->next = table[bucket];
        table[bucket] = node;
    }
    printf("Delete 114: %s\n", delete_key(table, 114) ? "deleted" : "not found");
    printf("Delete 999: %s\n", delete_key(table, 999) ? "deleted" : "not found");
    for (size_t b = 0; b < TABLE_SIZE; ++b)
        while (table[b] != NULL) {
            struct Node *old = table[b];
            table[b] = old->next;
            free(old);
        }
    return 0;
}
