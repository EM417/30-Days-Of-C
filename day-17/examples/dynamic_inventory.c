#include <stdio.h>
#include <stdlib.h>

struct Product
{
    int id;
    char name[50];
    int quantity;
    struct Product *next;
};

int add_product(struct Product **head, int id,
                const char *name, int quantity)
{
    struct Product *current = *head;

    while (current != NULL)
    {
        if (current->id == id)
        {
            return 0;
        }
        current = current->next;
    }

    struct Product *node = malloc(sizeof *node);

    if (node == NULL)
    {
        return -1;
    }

    node->id = id;
    int written = snprintf(node->name, sizeof node->name, "%s", name);

    if (written < 0 || (size_t)written >= sizeof node->name)
    {
        free(node);
        return 0;
    }

    node->quantity = quantity;
    node->next = NULL;

    if (*head == NULL)
    {
        *head = node;
        return 1;
    }

    current = *head;

    while (current->next != NULL)
    {
        current = current->next;
    }

    current->next = node;
    return 1;
}

const struct Product *find_product(const struct Product *head, int id)
{
    while (head != NULL)
    {
        if (head->id == id)
        {
            return head;
        }
        head = head->next;
    }

    return NULL;
}

int delete_product(struct Product **head, int id)
{
    struct Product **link = head;

    while (*link != NULL && (*link)->id != id)
    {
        link = &(*link)->next;
    }

    if (*link == NULL)
    {
        return 0;
    }

    struct Product *removed = *link;
    *link = removed->next;
    free(removed);
    return 1;
}

void display_products(const struct Product *head)
{
    if (head == NULL)
    {
        printf("Inventory is empty.\n");
        return;
    }

    while (head != NULL)
    {
        printf("ID: %d | Name: %s | Quantity: %d\n",
               head->id, head->name, head->quantity);
        head = head->next;
    }
}

long long total_quantity(const struct Product *head)
{
    long long total = 0;

    while (head != NULL)
    {
        total += head->quantity;
        head = head->next;
    }

    return total;
}

void free_inventory(struct Product *head)
{
    while (head != NULL)
    {
        struct Product *next = head->next;
        free(head);
        head = next;
    }
}

int main(void)
{
    struct Product *inventory = NULL;

    if (add_product(&inventory, 101, "Laptop", 12) != 1 ||
        add_product(&inventory, 102, "Mouse", 30) != 1 ||
        add_product(&inventory, 103, "Keyboard", 18) != 1)
    {
        fprintf(stderr, "Could not add all products.\n");
        free_inventory(inventory);
        return 1;
    }

    display_products(inventory);

    const struct Product *found = find_product(inventory, 102);

    if (found != NULL)
    {
        printf("Found product: %s\n", found->name);
    }

    printf("Total quantity: %lld\n", total_quantity(inventory));

    delete_product(&inventory, 102);

    printf("\nAfter deletion:\n");
    display_products(inventory);

    free_inventory(inventory);
    return 0;
}
