#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 10
struct Node { int key; struct Node *next; };

static struct Node *find(struct Node *table[], int key)
{
    size_t bucket = (size_t)key % TABLE_SIZE;
    for (struct Node *p = table[bucket]; p != NULL; p = p->next) {
        if (p->key == key) return p;
    }
    return NULL;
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
    printf("114: %s\n", find(table, 114) ? "found" : "not found");
    printf("999: %s\n", find(table, 999) ? "found" : "not found");
    for (size_t b = 0; b < TABLE_SIZE; ++b)
        while (table[b] != NULL) {
            struct Node *old = table[b];
            table[b] = old->next;
            free(old);
        }
    return 0;
}
