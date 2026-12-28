#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 10
struct Node { int key; struct Node *next; };

static int insert(struct Node *table[], int key)
{
    size_t bucket = (size_t)key % TABLE_SIZE;
    for (struct Node *p = table[bucket]; p != NULL; p = p->next) {
        if (p->key == key) return 0;
    }
    struct Node *node = malloc(sizeof *node);
    if (node == NULL) return -1;
    node->key = key;
    node->next = table[bucket];
    table[bucket] = node;
    return 1;
}

int main(void)
{
    struct Node *table[TABLE_SIZE] = {NULL};
    const int keys[] = {104, 114, 125};
    for (size_t i = 0; i < sizeof keys / sizeof keys[0]; ++i) {
        int result = insert(table, keys[i]);
        printf("Insert %d: %s\n", keys[i],
               result == 1 ? "success" :
               result == 0 ? "duplicate" : "allocation failure");
    }
    for (size_t b = 0; b < TABLE_SIZE; ++b) {
        while (table[b] != NULL) {
            struct Node *old = table[b];
            table[b] = old->next;
            free(old);
        }
    }
    return 0;
}
