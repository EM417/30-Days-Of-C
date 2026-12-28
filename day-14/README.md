# Day 14 — Dynamic Memory Allocation

**Phase III — Memory and Data Structures**  
**Language:** C17  
**Estimated learning time:** 3–4 hours  
**Practical project:** Dynamic Inventory Manager

## 1. Learning objectives

By the end of this lesson, you should be able to:

1. Explain why dynamic memory allocation is needed.
2. Understand the difference between stack and heap memory at an introductory level.
3. Allocate memory using `malloc()`.
4. Allocate and initialize memory using `calloc()`.
5. Resize allocated memory using `realloc()`.
6. Release allocated memory using `free()`.
7. Check whether memory allocation succeeded.
8. Avoid memory leaks and invalid memory access.
9. Use dynamically allocated arrays.
10. Build an inventory application whose product capacity is determined at runtime.

## 2. Why do we need dynamic memory allocation?

Consider this declaration:

```c
int numbers[100];
```

This creates an array with a fixed capacity of 100 integers.

What happens if your application needs to store 500 integers? You could increase the array size, but what if the application needs to store an unknown number of elements?

We need a way to request memory while the program is running.

That is the purpose of **dynamic memory allocation**.

Instead of deciding the complete storage capacity when writing the program, we can request memory based on information received during execution.

For example:

```text
How many products do you want to register?

User enters: 250

Application requests enough memory for 250 products.
```

## 3. Understanding stack and heap memory

A running program uses different memory regions for different purposes. Two important concepts are the stack and the heap.

![Conceptual memory layout](https://upload.wikimedia.org/wikipedia/commons/5/50/Program_memory_layout.pdf)

### Stack memory

The stack commonly stores function-call information and automatic local variables.

```c
int main(void)
{
    int quantity = 50;

    return 0;
}
```

The local variable `quantity` has automatic storage duration. Its lifetime is associated with execution of its containing block.

### Heap memory

The heap is the memory region used for dynamic allocation.

```c
int *numbers = malloc(5 * sizeof(int));
```

This requests enough memory to store five integers.

The allocated memory remains allocated until it is released with `free()` or the program terminates.

**Important distinction:** `numbers` is a pointer variable. The dynamically allocated memory is a separate object, and the pointer stores its address.

## 4. The malloc() function

`malloc()` means *memory allocation*. It requests a specified number of bytes and returns a pointer to the allocated memory.

It is declared in:

```c
#include <stdlib.h>
```

Syntax:

```c
pointer = malloc(number_of_bytes);
```

Example:

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *numbers = malloc(5 * sizeof(int));

    if (numbers == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    numbers[0] = 10;
    numbers[1] = 20;
    numbers[2] = 30;
    numbers[3] = 40;
    numbers[4] = 50;

    for (int i = 0; i < 5; i++)
    {
        printf("%d\n", numbers[i]);
    }

    free(numbers);

    return 0;
}
```

### Understanding the allocation

```c
malloc(5 * sizeof(int))
```

- `sizeof(int)` determines the size of one integer.
- Multiplying by five calculates the required number of bytes.
- `malloc()` requests that amount of memory.
- The returned pointer identifies the allocated region.

We use:

```c
if (numbers == NULL)
```

because allocation can fail. Never assume that a memory request always succeeds.

We finish with:

```c
free(numbers);
```

This releases the allocated memory.

## 5. The calloc() function

`calloc()` means *contiguous allocation*. It allocates memory for multiple elements and initializes all allocated bytes to zero.

Syntax:

```c
pointer = calloc(number_of_elements, size_of_each_element);
```

Example:

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *numbers = calloc(5, sizeof(int));

    if (numbers == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    for (int i = 0; i < 5; i++)
    {
        printf("%d\n", numbers[i]);
    }

    free(numbers);

    return 0;
}
```

Expected output:

```text
0
0
0
0
0
```

### malloc() versus calloc()

| Feature | malloc() | calloc() |
|---|---|---|
| Arguments | Total bytes | Element count and element size |
| Allocation | Yes | Yes |
| Initializes allocated bytes to zero | No | Yes |
| Requires stdlib.h | Yes | Yes |

Remember: `calloc()` zeroes the allocated bytes. This initializes integer elements to zero on ordinary supported implementations, but zeroed bytes are not a universal guarantee that every possible C data type has its desired semantic zero value.

## 6. The realloc() function

Suppose you initially allocated memory for five products. Later, the user wants to register another ten products. You need to resize the allocated memory.

That is what `realloc()` does.

Syntax:

```c
new_pointer = realloc(old_pointer, new_size);
```

Example:

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *numbers = malloc(3 * sizeof(int));

    if (numbers == NULL)
    {
        return 1;
    }

    numbers[0] = 10;
    numbers[1] = 20;
    numbers[2] = 30;

    int *temporary = realloc(numbers, 5 * sizeof(int));

    if (temporary == NULL)
    {
        free(numbers);
        return 1;
    }

    numbers = temporary;

    numbers[3] = 40;
    numbers[4] = 50;

    for (int i = 0; i < 5; i++)
    {
        printf("%d\n", numbers[i]);
    }

    free(numbers);

    return 0;
}
```

Expected output:

```text
10
20
30
40
50
```

### Why use a temporary pointer?

```c
int *temporary = realloc(numbers, 5 * sizeof(int));
```

We do not immediately write:

```c
numbers = realloc(numbers, 5 * sizeof(int));
```

If `realloc()` fails for a nonzero requested size, it returns `NULL` while the original allocation remains valid. Direct assignment would overwrite the only pointer to the original allocation, causing a memory leak.

The temporary pointer allows us to check the result before replacing the original pointer.

A successful `realloc()` may move the allocation to another memory location. Pointers into the old allocation must not be used after a successful resize.

## 7. The free() function

Every successful dynamic allocation should have a clearly defined ownership and release strategy.

```c
int *numbers = malloc(5 * sizeof(int));

if (numbers == NULL)
{
    return 1;
}

/* Use allocated memory. */

free(numbers);
numbers = NULL;
```

`free()` releases the allocation. Setting the pointer to `NULL` afterward is a useful defensive practice. It does not release memory itself; `free()` does that.

### What happens if we forget free()?

If a program loses the last usable reference to an allocation without releasing it, that allocation cannot be managed by the program anymore. This is called a **memory leak**.

### Important memory safety rules

| Mistake | Problem |
|---|---|
| Forgetting `free()` | Memory leak |
| Using memory after `free()` | Use-after-free |
| Calling `free()` twice on the same allocation | Undefined behaviour |
| Dereferencing a `NULL` pointer | Undefined behaviour |
| Accessing beyond allocated capacity | Undefined behaviour |
| Using an uninitialized pointer | Potential invalid memory access |

These are common causes of serious defects in C applications.

## 8. Dynamic arrays

A dynamically allocated array allows us to decide its capacity at runtime.

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int count;

    printf("How many numbers? ");
    scanf("%d", &count);

    if (count <= 0)
    {
        printf("Invalid count.\n");
        return 1;
    }

    int *numbers = malloc((size_t)count * sizeof(int));

    if (numbers == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    for (int i = 0; i < count; i++)
    {
        printf("Enter number %d: ", i + 1);
        scanf("%d", &numbers[i]);
    }

    printf("\nStored numbers:\n");

    for (int i = 0; i < count; i++)
    {
        printf("%d\n", numbers[i]);
    }

    free(numbers);

    return 0;
}
```

This is the first important transition: previously, the array capacity was determined by the program's source code. Now, the capacity can be determined by the user while the application is running.

*Engineering note:* This example introduces allocation. We will strengthen input validation and allocation-size overflow protection in the practical project.

## 9. Guided practical lab — Dynamic Inventory Manager

We will extend our Inventory Management System.

Previously, we used:

```c
#define MAX_PRODUCTS 50

struct Product products[MAX_PRODUCTS];
```

That means the application has a fixed capacity of 50 products.

Today, we will replace that fixed-capacity storage with dynamic memory.

### Product structure

```c
struct Product
{
    int id;
    char name[50];
    int quantity;
};
```

### Complete implementation

Create `dynamic_inventory.c`.

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <stdint.h>

struct Product
{
    int id;
    char name[50];
    int quantity;
};

int main(void)
{
    size_t capacity;

    printf("How many products do you want to register? ");

    if (scanf("%zu", &capacity) != 1 || capacity == 0)
    {
        printf("Invalid product count.\n");
        return 1;
    }

    if (capacity > SIZE_MAX / sizeof(struct Product))
    {
        printf("Requested capacity is too large.\n");
        return 1;
    }

    struct Product *products = calloc(
        capacity,
        sizeof(struct Product)
    );

    if (products == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    for (size_t i = 0; i < capacity; i++)
    {
        printf("\nRegister product %zu\n", i + 1);

        printf("Product ID: ");

        if (scanf("%d", &products[i].id) != 1 ||
            products[i].id <= 0)
        {
            printf("Invalid product ID.\n");
            free(products);
            return 1;
        }

        for (size_t j = 0; j < i; j++)
        {
            if (products[j].id == products[i].id)
            {
                printf("Duplicate product ID.\n");
                free(products);
                return 1;
            }
        }

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            /* Discard remaining input. */
        }

        printf("Product name: ");

        if (fgets(products[i].name,
                  sizeof(products[i].name),
                  stdin) == NULL)
        {
            printf("Unable to read product name.\n");
            free(products);
            return 1;
        }

        char *newline = strchr(products[i].name, '\n');

        if (newline != NULL)
        {
            *newline = '\0';
        }
        else
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                /* Discard excess input. */
            }
        }

        if (products[i].name[0] == '\0')
        {
            printf("Product name cannot be empty.\n");
            free(products);
            return 1;
        }

        printf("Quantity: ");

        if (scanf("%d", &products[i].quantity) != 1 ||
            products[i].quantity < 0)
        {
            printf("Invalid quantity.\n");
            free(products);
            return 1;
        }
    }

    printf("\n=== INVENTORY RECORDS ===\n");

    long long total_quantity = 0;

    for (size_t i = 0; i < capacity; i++)
    {
        printf("\nProduct ID: %d\n", products[i].id);
        printf("Name: %s\n", products[i].name);
        printf("Quantity: %d\n", products[i].quantity);

        total_quantity += products[i].quantity;
    }

    printf("\nTotal quantity: %lld\n", total_quantity);

    printf("\nMemory allocation completed for %zu products.\n",
           capacity);

    free(products);
    products = NULL;

    printf("Allocated memory released successfully.\n");

    return 0;
}
```

### Compile and run on Windows

```powershell
gcc -std=c17 -Wall -Wextra -Wpedantic dynamic_inventory.c -o dynamic_inventory.exe
.\dynamic_inventory.exe
```

### What changed compared with previous days?

| Earlier implementation | Day 14 implementation |
|---|---|
| Fixed-size array | Dynamically allocated array |
| Capacity decided in source code | Capacity supplied at runtime |
| Automatic array storage | Explicit dynamic allocation |
| No allocation failure handling | Allocation failure checked |
| No explicit array release | Memory released with `free()` |

This is a meaningful architectural change in our capstone.

*The guided implementation is an introductory allocation exercise, not yet a production-grade inventory application. In particular, we will improve its input handling and make capacity growth safer in later implementation work.*

## 10. Independent exercises

### Level A — Allocation fundamentals

1. Allocate memory for five integers using `malloc()`.
2. Assign values to the allocated elements.
3. Print the elements.
4. Release the allocated memory.
5. Explain why checking for `NULL` is necessary.

### Level B — Allocation techniques

6. Allocate ten integers using `calloc()`. Observe their initial values.
7. Allocate memory for three integers and resize it to six using `realloc()`.
8. Explain why a temporary pointer should receive the result of `realloc()`.
9. Write a program that accepts the array size from the user.
10. Identify the memory leak in a deliberately incorrect program.

### Level C — Engineering

11. Create a dynamically allocated array of five product structures.
12. Accept product records from the user.
13. Display all products.
14. Release the allocated memory correctly.
15. Explain the difference between the pointer variable and the dynamically allocated object.

### Engineering challenge

Build a Dynamic Inventory Manager that:

- Accepts an initial product capacity.
- Allocates memory dynamically.
- Registers products.
- Displays product information.
- Calculates total quantity.
- Releases allocated memory safely.

We will introduce automatic capacity expansion as an extension once the fundamental allocation operations are understood.

## 11. Assessment checklist

| Competency | Expected result |
|---|---|
| Dynamic allocation | Explain why it is needed |
| malloc | Allocate memory correctly |
| calloc | Allocate zero-initialized storage |
| realloc | Resize memory safely |
| free | Release allocated memory |
| Allocation failure | Handle `NULL` |
| Memory leaks | Identify and prevent them |
| Dynamic arrays | Store a runtime-defined number of elements |
| Ownership | Identify who is responsible for releasing memory |

## 12. Connection to the next lessons

Day 14 introduces allocation. The following lessons deepen our understanding of how to manage that memory correctly.

- **Day 15:** Stack, heap, ownership, and memory safety.
- **Day 16:** Recursion.
- **Day 17:** Linked lists, stacks, and queues.
- **Day 18:** Hash tables and efficient lookup.

## Completion rule

Publishing this lesson does not mean Day 14 is complete. Completion requires the learner to implement the practical application, attempt the independent exercises, and demonstrate the expected competencies.

---

## Lesson navigation

[← Day 13](../day-13/README.md) · [Day 15 →](../day-15/README.md)

---

## Lesson navigation

[← Day 13](../day-13/README.md) · [Day 15 →](../day-15/README.md)
