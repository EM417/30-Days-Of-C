#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 10
#define NAME_SIZE 50

struct Product {
    int id;
    char name[NAME_SIZE];
    int quantity;
    struct Product *next;
};

static size_t hash_function(int id)
{
    /* Public operations require a positive product ID. */
    return (size_t)id % TABLE_SIZE;
}

/* 1 = inserted, 0 = invalid/duplicate, -1 = allocation failure. */
static int insert_product(struct Product *table[],
                          int id, const char *name, int quantity)
{
    if (id <= 0 || name == NULL || name[0] == '\0' ||
        strlen(name) >= NAME_SIZE || quantity < 0) {
        return 0;
    }

    size_t bucket = hash_function(id);
    for (struct Product *p = table[bucket]; p != NULL; p = p->next) {
        if (p->id == id) return 0;
    }

    struct Product *node = malloc(sizeof *node);
    if (node == NULL) return -1;

    node->id = id;
    node->quantity = quantity;
    (void)snprintf(node->name, sizeof node->name, "%s", name);
    node->next = table[bucket];
    table[bucket] = node;
    return 1;
}

static struct Product *find_product(struct Product *table[], int id)
{
    if (id <= 0) return NULL;
    size_t bucket = hash_function(id);
    for (struct Product *p = table[bucket]; p != NULL; p = p->next) {
        if (p->id == id) return p;
    }
    return NULL;
}

static int delete_product(struct Product *table[], int id)
{
    if (id <= 0) return 0;
    size_t bucket = hash_function(id);
    struct Product **link = &table[bucket];
    while (*link != NULL) {
        if ((*link)->id == id) {
            struct Product *removed = *link;
            *link = removed->next;
            free(removed);
            return 1;
        }
        link = &(*link)->next;
    }
    return 0;
}

static void display_inventory(struct Product *table[])
{
    for (size_t b = 0; b < TABLE_SIZE; ++b) {
        printf("Bucket %zu:", b);
        for (struct Product *p = table[b]; p != NULL; p = p->next) {
            printf(" [ID %d | %s | quantity %d]", p->id, p->name, p->quantity);
        }
        putchar('\n');
    }
}

static void free_inventory(struct Product *table[])
{
    for (size_t b = 0; b < TABLE_SIZE; ++b) {
        while (table[b] != NULL) {
            struct Product *old = table[b];
            table[b] = old->next;
            free(old);
        }
    }
}

int main(void)
{
    struct Product *table[TABLE_SIZE] = {NULL};
    int a = insert_product(table, 104, "Laptop", 12);
    int b = insert_product(table, 114, "Mouse", 35);
    int c = insert_product(table, 125, "Keyboard", 18);

    if (a != 1 || b != 1 || c != 1) {
        fputs("Could not initialize demonstration inventory.\n", stderr);
        free_inventory(table);
        return 1;
    }

    puts("Initial inventory (104 and 114 collide):");
    display_inventory(table);

    struct Product *match = find_product(table, 114);
    if (match != NULL) {
        printf("\nFound: %s, quantity %d\n", match->name, match->quantity);
    }

    puts("\nDeleting product ID 114...");
    (void)delete_product(table, 114);
    puts("Inventory after deletion:");
    display_inventory(table);

    free_inventory(table);
    return 0;
}
