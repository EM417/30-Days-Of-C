#include <stdlib.h>
#include "stack.h"

struct Stack {
    int *items;
    size_t capacity;
    size_t count;
};

Stack *stack_create(size_t capacity)
{
    if (capacity == 0 || capacity > (size_t)-1 / sizeof(int)) {
        return NULL;
    }

    Stack *stack = malloc(sizeof *stack);
    if (stack == NULL) {
        return NULL;
    }

    stack->items = malloc(capacity * sizeof *stack->items);
    if (stack->items == NULL) {
        free(stack);
        return NULL;
    }

    stack->capacity = capacity;
    stack->count = 0;
    return stack;
}

void stack_destroy(Stack *stack)
{
    if (stack != NULL) {
        free(stack->items);
        free(stack);
    }
}

bool stack_push(Stack *stack, int value)
{
    if (stack == NULL || stack->count == stack->capacity) {
        return false;
    }

    stack->items[stack->count] = value;
    stack->count++;
    return true;
}

bool stack_pop(Stack *stack, int *value)
{
    if (stack == NULL || value == NULL || stack->count == 0) {
        return false;
    }

    stack->count--;
    *value = stack->items[stack->count];
    return true;
}

bool stack_peek(const Stack *stack, int *value)
{
    if (stack == NULL || value == NULL || stack->count == 0) {
        return false;
    }

    *value = stack->items[stack->count - 1];
    return true;
}

bool stack_is_empty(const Stack *stack)
{
    return stack == NULL || stack->count == 0;
}

size_t stack_size(const Stack *stack)
{
    return stack == NULL ? 0 : stack->count;
}
