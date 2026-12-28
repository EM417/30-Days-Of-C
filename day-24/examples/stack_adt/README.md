# Stack ADT Example

This example demonstrates an opaque stack interface. The caller sees only the declarations in `stack.h`; the array, capacity, and count are private to `stack.c`.

Compile from this directory:

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic main.c stack.c -o stack_demo
./stack_demo
```

The stack has a fixed capacity selected at creation. `stack_push` returns false when the stack is full or the pointer is null. `stack_pop` and `stack_peek` return false when the operation cannot be performed. The caller owns the stack and must call `stack_destroy` once when finished.
