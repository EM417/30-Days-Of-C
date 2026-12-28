#ifndef STACK_H
#define STACK_H

#include <stdbool.h>
#include <stddef.h>

typedef struct Stack Stack;

Stack *stack_create(size_t capacity);
void stack_destroy(Stack *stack);
bool stack_push(Stack *stack, int value);
bool stack_pop(Stack *stack, int *value);
bool stack_peek(const Stack *stack, int *value);
bool stack_is_empty(const Stack *stack);
size_t stack_size(const Stack *stack);

#endif
