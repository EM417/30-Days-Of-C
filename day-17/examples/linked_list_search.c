#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

const struct Node *find_value(const struct Node *head, int target)
{
    const struct Node *current = head;

    while (current != NULL)
    {
        if (current->data == target)
        {
            return current;
        }

        current = current->next;
    }

    return NULL;
}

void free_list(struct Node *head)
{
    while (head != NULL)
    {
        struct Node *next = head->next;
        free(head);
        head = next;
    }
}

int main(void)
{
    struct Node *first = malloc(sizeof *first);
    struct Node *second = malloc(sizeof *second);

    if (first == NULL || second == NULL)
    {
        free(first);
        free(second);
        return 1;
    }

    first->data = 15;
    first->next = second;
    second->data = 25;
    second->next = NULL;

    const struct Node *found = find_value(first, 25);

    if (found != NULL)
    {
        printf("Found: %d\n", found->data);
    }
    else
    {
        printf("Value not found.\n");
    }

    free_list(first);
    return 0;
}
