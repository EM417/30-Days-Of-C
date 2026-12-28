#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

int push_front(struct Node **head, int value)
{
    struct Node *node = malloc(sizeof *node);

    if (node == NULL)
    {
        return 0;
    }

    node->data = value;
    node->next = *head;
    *head = node;
    return 1;
}

int append(struct Node **head, int value)
{
    struct Node *node = malloc(sizeof *node);

    if (node == NULL)
    {
        return 0;
    }

    node->data = value;
    node->next = NULL;

    if (*head == NULL)
    {
        *head = node;
        return 1;
    }

    struct Node *current = *head;

    while (current->next != NULL)
    {
        current = current->next;
    }

    current->next = node;
    return 1;
}

void display_list(const struct Node *head)
{
    for (const struct Node *current = head;
         current != NULL;
         current = current->next)
    {
        printf("%d ", current->data);
    }
    printf("\n");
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
    struct Node *head = NULL;

    if (!append(&head, 20) ||
        !push_front(&head, 10) ||
        !append(&head, 30))
    {
        fprintf(stderr, "Memory allocation failed.\n");
        free_list(head);
        return 1;
    }

    display_list(head);
    free_list(head);
    return 0;
}
