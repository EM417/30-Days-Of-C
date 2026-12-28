#include <stdio.h>
#include "stack.h"

int main(void)
{
    Stack *stack = stack_create(5);
    if (stack == NULL) {
        fprintf(stderr, "Could not create stack.\n");
        return 1;
    }

    if (!stack_push(stack, 10) || !stack_push(stack, 20) ||
        !stack_push(stack, 30)) {
        fprintf(stderr, "Could not push item.\n");
        stack_destroy(stack);
        return 1;
    }

    int top;
    if (stack_peek(stack, &top)) {
        printf("Top item: %d\n", top);
    }

    while (stack_pop(stack, &top)) {
        printf("Popped: %d\n", top);
    }

    printf("Stack empty: %s\n", stack_is_empty(stack) ? "yes" : "no");
    stack_destroy(stack);
    return 0;
}
