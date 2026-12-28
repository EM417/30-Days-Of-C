#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

int main(void)
{
    struct Node *node = malloc(sizeof *node);

    if (node == NULL)
    {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    node->data = 42;
    node->next = NULL;

    printf("Node value: %d\n", node->data);

    free(node);
    return 0;
}
