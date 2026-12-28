#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Stack
{
    struct Node *top;
};

void initialize_stack(struct Stack *stack)
{
    stack->top = NULL;
}

int push(struct Stack *stack, int value)
{
    struct Node *node = malloc(sizeof *node);

    if (node == NULL)
    {
        return 0;
    }

    node->data = value;
    node->next = stack->top;
    stack->top = node;
    return 1;
}

int pop(struct Stack *stack, int *value)
{
    if (stack->top == NULL)
    {
        return 0;
    }

    struct Node *removed = stack->top;
    *value = removed->data;
    stack->top = removed->next;
    free(removed);
    return 1;
}

int peek(const struct Stack *stack, int *value)
{
    if (stack->top == NULL)
    {
        return 0;
    }

    *value = stack->top->data;
    return 1;
}

void clear_stack(struct Stack *stack)
{
    int ignored;

    while (pop(stack, &ignored))
    {
        /* pop releases each node */
    }
}

int main(void)
{
    struct Stack stack;
    int value;

    initialize_stack(&stack);

    if (!push(&stack, 10) ||
        !push(&stack, 20) ||
        !push(&stack, 30))
    {
        fprintf(stderr, "Memory allocation failed.\n");
        clear_stack(&stack);
        return 1;
    }

    if (peek(&stack, &value))
    {
        printf("Top: %d\n", value);
    }

    while (pop(&stack, &value))
    {
        printf("Popped: %d\n", value);
    }

    clear_stack(&stack);
    return 0;
}
