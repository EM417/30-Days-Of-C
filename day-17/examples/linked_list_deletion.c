#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

int delete_value(struct Node **head, int target)
{
    struct Node **link = head;

    while (*link != NULL && (*link)->data != target)
    {
        link = &(*link)->next;
    }

    if (*link == NULL)
    {
        return 0;
    }

    struct Node *removed = *link;
    *link = removed->next;
    free(removed);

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
    struct Node *first = malloc(sizeof *first);
    struct Node *second = malloc(sizeof *second);
    struct Node *third = malloc(sizeof *third);

    if (first == NULL || second == NULL || third == NULL)
    {
        free(first);
        free(second);
        free(third);
        return 1;
    }

    first->data = 10;
    first->next = second;
    second->data = 20;
    second->next = third;
    third->data = 30;
    third->next = NULL;

    delete_value(&first, 20);
    display_list(first);

    free_list(first);
    return 0;
}
