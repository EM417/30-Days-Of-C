# Day 15 — Stack, Heap, Memory Ownership, and Memory Safety

**Phase III — Memory and Data Structures**  
**Language:** C17  
**Estimated learning time:** 3–4 hours  
**Practical project:** Memory-Safe Product Manager

## 1. Learning objectives

By the end of this lesson, you should be able to:

1. Explain stack and heap memory.
2. Understand the lifetime of variables and dynamically allocated objects.
3. Distinguish between a pointer and the memory it references.
4. Explain memory ownership.
5. Identify memory leaks, dangling pointers, and use-after-free errors.
6. Understand double-free errors and invalid memory access.
7. Recognize shallow-copy problems involving pointers.
8. Implement safer memory-management practices.
9. Design functions that clearly communicate memory ownership.

## 2. Understanding memory more deeply

In Day 14, we introduced two important memory regions: stack and heap.

### 2.1 Stack memory

Consider:

```c
#include <stdio.h>

void display_quantity(void)
{
    int quantity = 50;

    printf("Quantity: %d\\n", quantity);
}

int main(void)
{
    display_quantity();
    return 0;
}
```

The local variable `quantity` has automatic storage duration. Its lifetime ends when execution leaves its block.

The key idea: an automatic local variable does not remain valid after its lifetime ends.

### 2.2 Heap memory

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *quantity = malloc(sizeof *quantity);

    if (quantity == NULL)
    {
        return 1;
    }

    *quantity = 50;
    printf("Quantity: %d\\n", *quantity);

    free(quantity);
    quantity = NULL;

    return 0;
}
```

The dynamically allocated integer remains allocated until it is released with `free()` or the program terminates.

Notice the distinction:
- `int *quantity;` declares a pointer object.
- `malloc(sizeof *quantity)` requests a separate dynamically allocated object.
- The pointer stores the address used to access that object.

### 2.3 Stack versus heap

| Property | Stack (typical implementation) | Heap (typical implementation) |
|---|---|---|
| Common purpose | Function calls and automatic local variables | Dynamic allocation |
| Allocation | Usually automatic | Explicit allocation |
| Lifetime | Determined by storage duration and scope rules | Until released or program termination |
| Management | Compiler/runtime | Programmer |
| Typical risk | Returning addresses of expired local objects | Leaks and invalid memory access |

**Important:** Stack and heap are common implementation concepts. The C standard specifies storage duration and object lifetime; it does not require every implementation to organize memory into these exact physical regions.

## 3. Understanding object lifetime

A variable or allocated object has a lifetime: the period during program execution when that object exists.

This function is incorrect:

```c
int *create_quantity(void)
{
    int quantity = 100;
    return &quantity;
}
```

It returns the address of an automatic local variable. That variable's lifetime ends when the function returns. The returned pointer cannot be used to access a live object.

A valid alternative is to allocate an object dynamically:

```c
#include <stdlib.h>

int *create_quantity(void)
{
    int *quantity = malloc(sizeof *quantity);

    if (quantity == NULL)
    {
        return NULL;
    }

    *quantity = 100;
    return quantity;
}
```

The caller receives the pointer and becomes responsible for releasing the allocation. This leads to memory ownership.

## 4. Memory ownership

Memory ownership answers a fundamental question:

**Which part of the program is responsible for releasing dynamically allocated memory?**

C does not enforce ownership automatically. We establish ownership through program design, function contracts, and disciplined cleanup.

### 4.1 Ownership transfer

```c
#include <stdio.h>
#include <stdlib.h>

int *create_numbers(void)
{
    int *numbers = malloc(3 * sizeof *numbers);

    if (numbers == NULL)
    {
        return NULL;
    }

    numbers[0] = 10;
    numbers[1] = 20;
    numbers[2] = 30;

    return numbers;
}

int main(void)
{
    int *values = create_numbers();

    if (values == NULL)
    {
        return 1;
    }

    for (int i = 0; i < 3; i++)
    {
        printf("%d\\n", values[i]);
    }

    free(values);
    values = NULL;

    return 0;
}
```

Ownership sequence:

1. `create_numbers()` allocates memory.
2. It returns the pointer to the caller.
3. `main()` receives the allocation.
4. `main()` becomes responsible for releasing it.
5. `free(values)` releases the allocation.

### 4.2 Owning versus borrowing

- **Owning pointer:** the code holding this responsibility must ensure the allocation is released exactly once.
- **Borrowed pointer:** a function may use the object but must not release it or retain it beyond the object's lifetime unless a separate contract allows that.

For each pointer parameter, document whether the function borrows the object or takes ownership.

## 5. Memory leaks

A memory leak occurs when an allocation remains unreleased and the program has lost the ability to manage it.

Incorrect example:

```c
#include <stdlib.h>

int main(void)
{
    int *numbers = malloc(5 * sizeof *numbers);

    if (numbers == NULL)
    {
        return 1;
    }

    numbers = malloc(10 * sizeof *numbers);

    if (numbers == NULL)
    {
        return 1;
    }

    free(numbers);
    return 0;
}
```

The first allocation is overwritten by the second allocation. The program loses its pointer to the first allocation and cannot release it.

Correct sequence:

```c
int *numbers = malloc(5 * sizeof *numbers);

if (numbers == NULL)
{
    return 1;
}

free(numbers);
numbers = NULL;

numbers = malloc(10 * sizeof *numbers);

if (numbers == NULL)
{
    return 1;
}

free(numbers);
numbers = NULL;
```

A better design may resize an existing allocation with `realloc()`, as introduced on Day 14. Remember to use a temporary pointer when doing so.

## 6. Dangling pointers and use-after-free

A dangling pointer is a pointer whose former target object is no longer alive or valid to access.

```c
#include <stdlib.h>

int main(void)
{
    int *number = malloc(sizeof *number);

    if (number == NULL)
    {
        return 1;
    }

    *number = 100;
    free(number);

    /* Do not read or write through number here. */

    number = NULL;
    return 0;
}
```

Accessing the released object through the old pointer would be a use-after-free error and has undefined behaviour.

Setting a pointer to `NULL` after release is a useful defensive practice. It does not update any other pointer that might refer to the same allocation.

## 7. Double-free errors

Releasing the same allocation more than once is undefined behaviour.

Incorrect:

```c
free(number);
free(number); /* Invalid: the same allocation is freed twice. */
```

Safer for one pointer:

```c
free(number);
number = NULL;
free(number); /* Safe: free(NULL) does nothing. */
```

However, setting one pointer to `NULL` does not make other aliases safe. Ownership must be clear so that only the owner releases the allocation.

## 8. Shallow copy and pointer ownership

Consider:

```c
struct Product
{
    int id;
    int *quantity;
};
```

When we write:

```c
struct Product second = first;
```

C copies the structure's member values. It copies the pointer value, not the dynamically allocated object.

If `first.quantity` points to an allocated integer, then `second.quantity` points to that same integer.

This is a **shallow copy**. Both structures now alias the same allocation.

Consequences:
- Changing the integer through one pointer is visible through the other.
- Releasing the allocation through one structure leaves the other pointer dangling.
- Releasing through both structures causes a double-free error.

### 8.1 Deep copy

A deep copy allocates independent storage for the pointed-to data and copies the data into it.

```c
#include <stdlib.h>

struct Product
{
    int id;
    int *quantity;
};

int main(void)
{
    struct Product first;
    struct Product second;

    first.id = 101;
    first.quantity = malloc(sizeof *first.quantity);

    if (first.quantity == NULL)
    {
        return 1;
    }

    *first.quantity = 50;

    second.id = first.id;
    second.quantity = malloc(sizeof *second.quantity);

    if (second.quantity == NULL)
    {
        free(first.quantity);
        return 1;
    }

    *second.quantity = *first.quantity;

    free(first.quantity);
    free(second.quantity);

    return 0;
}
```

Each structure owns a separate allocation, so each can be released independently.

## 9. Safer memory-management patterns

### Pattern A — Allocate, check, use, release

```c
int *values = malloc(5 * sizeof *values);

if (values == NULL)
{
    return 1;
}

/* Use values. */

free(values);
values = NULL;
```

### Pattern B — Single cleanup path

When a function has multiple allocations, a cleanup section can reduce duplicated release logic.

```c
#include <stdlib.h>

int main(void)
{
    int *numbers = NULL;
    double *prices = NULL;
    int result = 1;

    numbers = malloc(5 * sizeof *numbers);

    if (numbers == NULL)
    {
        goto cleanup;
    }

    prices = malloc(5 * sizeof *prices);

    if (prices == NULL)
    {
        goto cleanup;
    }

    /* Use both allocations. */
    result = 0;

cleanup:
    free(prices);
    free(numbers);

    return result;
}
```

Here, `goto` is used for a controlled cleanup path. It is not a general replacement for structured programming.

### Pattern C — Explicit ownership contracts

For every function that handles dynamic memory, ask:

1. Does it allocate memory?
2. Does it take ownership of an existing allocation?
3. Does it borrow a pointer without taking ownership?
4. Does it release memory?
5. Does the caller remain responsible for cleanup?

These questions help prevent ambiguous ownership.

## 10. Guided practical lab — Memory-Safe Product Manager

We will improve the memory design of our Inventory Management System.

Previously, product names used a fixed-size character array:

```c
char name[50];
```

Now we will use a pointer:

```c
char *name;
```

The name will have its own dynamic allocation.

### Ownership contract

- A product owns its dynamically allocated name.
- A successfully created product owns its product allocation.
- `destroy_product()` releases both the name and product allocation.
- `display_product()` borrows the product pointer; it must not free it.
- `clone_product()` creates an independent deep copy.
- The caller must destroy every successfully created product.

### Complete implementation

Create `memory_safe_product.c`.

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product
{
    int id;
    char *name;
    int quantity;
};

struct Product *create_product(
    int id,
    const char *name,
    int quantity
)
{
    if (name == NULL || id <= 0 || quantity < 0)
    {
        return NULL;
    }

    struct Product *product = malloc(sizeof *product);

    if (product == NULL)
    {
        return NULL;
    }

    product->name = malloc(strlen(name) + 1);

    if (product->name == NULL)
    {
        free(product);
        return NULL;
    }

    strcpy(product->name, name);

    product->id = id;
    product->quantity = quantity;

    return product;
}

void display_product(const struct Product *product)
{
    if (product == NULL)
    {
        return;
    }

    printf("ID: %d\\n", product->id);
    printf("Name: %s\\n", product->name);
    printf("Quantity: %d\\n", product->quantity);
}

void destroy_product(struct Product *product)
{
    if (product == NULL)
    {
        return;
    }

    free(product->name);
    free(product);
}

struct Product *clone_product(const struct Product *source)
{
    if (source == NULL)
    {
        return NULL;
    }

    return create_product(
        source->id,
        source->name,
        source->quantity
    );
}

int main(void)
{
    struct Product *first = create_product(
        101,
        "Laptop",
        20
    );

    if (first == NULL)
    {
        return 1;
    }

    struct Product *second = clone_product(first);

    if (second == NULL)
    {
        destroy_product(first);
        return 1;
    }

    display_product(first);

    printf("\\nCloned product:\\n");
    display_product(second);

    destroy_product(first);
    destroy_product(second);

    first = NULL;
    second = NULL;

    return 0;
}
```

### What makes this implementation important?

We now have:
- A structure that owns dynamically allocated data.
- A constructor-like function that creates an object.
- A destructor-like function that releases it.
- A display function that borrows the object.
- A cloning function that performs a deep copy.

These are foundational patterns for building larger C systems.

## 11. Independent exercises

### Level A — Memory lifetime

1. Explain the lifetime of a local variable.
2. Explain how the lifetime of dynamically allocated memory differs.
3. Identify the problem in a function that returns the address of a local variable.
4. Explain what a dangling pointer is.
5. Explain why setting a pointer to `NULL` after `free()` can be useful.

### Level B — Memory ownership

6. Write a function that allocates and returns an integer pointer.
7. Write a caller that receives and releases that allocation.
8. Identify a memory leak caused by overwriting a pointer.
9. Identify a double-free error.
10. Explain the difference between borrowing and owning a pointer.

### Level C — Structures and safety

11. Create a structure containing a dynamically allocated string.
12. Implement a function that creates the structure.
13. Implement a function that destroys it.
14. Copy the structure using a shallow copy and explain the problem.
15. Implement a deep-copy function.

### Engineering challenge

Build a Memory-Safe Product Manager that:
- Creates products dynamically.
- Stores product names dynamically.
- Displays product records.
- Supports deep copying.
- Releases every allocation.
- Has clear ownership rules.

## 12. Assessment checklist

| Competency | Expected result |
|---|---|
| Stack and heap | Explain their typical roles |
| Object lifetime | Identify when an object becomes invalid |
| Ownership | Identify who releases an allocation |
| Memory leaks | Detect and prevent them |
| Dangling pointers | Identify invalid references |
| Use-after-free | Explain the defect |
| Double-free | Prevent repeated release |
| Shallow copy | Explain shared pointer ownership |
| Deep copy | Create independent allocations |
| Cleanup | Release all owned memory safely |

## 13. Connection to the next lessons

Day 15 gives us the memory-management foundation required for more complex data structures.

- **Day 16:** Recursion.
- **Day 17:** Linked lists, stacks, and queues.
- **Day 18:** Hash tables and efficient lookup.

Linked lists will be particularly important because their nodes are dynamically allocated and connected using pointers.

## Completion rule

Publishing this lesson does not mean Day 15 is complete. Completion requires the learner to implement the practical application, attempt the independent exercises, and demonstrate the expected competencies.

---

## Lesson navigation

[← Day 14](../day-14/README.md) · [Day 16 →](../day-16/README.md)
