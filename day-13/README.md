# Day 13 — Pointer Arithmetic and Pointer–Array Relationships

**Phase III — Memory and Data Structures**  
**Language:** C17  
**Estimated learning time:** 3–4 hours  
**Practical project:** Pointer-Based Inventory Analyzer

## Learning objectives

By the end of this lesson, you should be able to:

1. Explain the relationship between arrays and pointers.
2. Understand pointer arithmetic.
3. Navigate an array using pointers instead of array indexing.
4. Explain how pointer arithmetic accounts for data types and object sizes.
5. Understand array-to-pointer conversion.
6. Pass arrays to functions using pointers.
7. Traverse arrays of structures using pointers.
8. Use pointer subtraction to calculate the distance between elements.
9. Recognize invalid pointer operations and avoid undefined behaviour.
10. Build an interactive C program using pointer-based array traversal.

## 1. The relationship between arrays and pointers

Consider this array:

```c
int numbers[5] = {10, 20, 30, 40, 50};
```

The array contains five consecutive integer elements. We can access them with array indexing:

```c
printf("%d\n", numbers[0]);
printf("%d\n", numbers[1]);
printf("%d\n", numbers[2]);
```

We can also access the same elements with pointer arithmetic and dereferencing:

```c
printf("%d\n", *(numbers + 0));
printf("%d\n", *(numbers + 1));
printf("%d\n", *(numbers + 2));
```

These expressions are equivalent:

| Array notation | Pointer notation |
|---|---|
| `numbers[0]` | `*(numbers + 0)` |
| `numbers[1]` | `*(numbers + 1)` |
| `numbers[2]` | `*(numbers + 2)` |
| `numbers[i]` | `*(numbers + i)` |

In most expressions, an array expression is converted to a pointer to its first element. This is called **array-to-pointer conversion**, sometimes informally called array decay.

For this array, the converted expression `numbers` points to the first element, just as `&numbers[0]` does.

This conversion does not happen in every context. Important exceptions include when an array is the operand of `sizeof` or the unary address-of operator `&`.

### Array and pointer are not the same thing

An array is an object that contains its elements. A pointer is a separate object that stores an address. Although an array expression is often converted to a pointer, an array itself is not a pointer variable.

Compare:

```c
int numbers[5];
int *ptr = numbers;

printf("Array size: %zu\n", sizeof(numbers));
printf("Pointer size: %zu\n", sizeof(ptr));
```

The first expression reports the total size of the array in bytes. The second reports the size of the pointer object. These sizes are not necessarily equal.

## 2. Pointer arithmetic

Consider:

```c
int numbers[] = {10, 20, 30, 40, 50};
int *ptr = numbers;

printf("%d\n", *ptr);
```

The pointer initially refers to the first element, so dereferencing it reads 10.

Now:

```c
ptr++;
printf("%d\n", *ptr);
```

The pointer advances to the next integer element. The output is 20.

Pointer arithmetic is scaled by the size of the pointed-to type. If `sizeof(int)` is four bytes on the target platform, advancing an `int *` by one element advances its address by four bytes. Do not assume that every platform uses four-byte integers; use `sizeof` to inspect the actual size.

Conceptually:

```c
ptr + n
```

refers to the element n positions after the element currently referenced, provided the resulting pointer remains within the same array object or one position past its end.

The byte offset is:

[
n \times sizeof(*ptr)
]

### Experiment

```c
#include <stdio.h>

int main(void)
{
    int numbers[] = {10, 20, 30, 40};

    int *ptr = numbers;

    printf("First value: %d\n", *ptr);

    ptr++;

    printf("Second value: %d\n", *ptr);

    ptr += 2;

    printf("Fourth value: %d\n", *ptr);

    return 0;
}
```

Expected output:

```text
First value: 10
Second value: 20
Fourth value: 40
```

## 3. Pointer increment, decrement, and offsets

| Operation | Meaning |
|---|---|
| `ptr++` | Advance one element |
| `ptr--` | Move back one element |
| `ptr + n` | Calculate a pointer n elements forward |
| `ptr - n` | Calculate a pointer n elements backward |
| `ptr += n` | Advance by n elements |
| `ptr -= n` | Move backward by n elements |

Example:

```c
int values[] = {5, 10, 15, 20, 25};
int *ptr = values;

printf("%d\n", *ptr);

ptr += 3;
printf("%d\n", *ptr);

ptr--;
printf("%d\n", *ptr);
```

Output:

```text
5
20
15
```

### Two expressions that look similar but behave differently

```c
*ptr++
```

This dereferences the current pointer and then advances the pointer. The expression's value is the value at the original location.

```c
(*ptr)++
```

This increments the value stored at the location. The pointer itself does not move.

Parentheses change which operation is applied to the pointer and which is applied to the pointed-to value.

## 4. Pointer arithmetic with different data types

Consider:

```c
int *int_ptr;
double *double_ptr;
char *char_ptr;
```

Each pointer advances according to the size of the type it points to. For example:

```c
int numbers[] = {10, 20, 30};
int *ptr = numbers;

printf("Pointed-to type size: %zu bytes\n", sizeof(*ptr));
```

For a pointer to `double`, `sizeof(*ptr)` reports the size of a double. For a pointer to `char`, it reports the size of a character, which is one byte by definition in C.

The key rule is that pointer arithmetic is measured in elements of the pointed-to type, not raw bytes.

## 5. Traversing arrays using pointers

An index-based loop:

```c
int numbers[] = {10, 20, 30, 40, 50};
int size = 5;

for (int i = 0; i < size; i++)
{
    printf("%d\n", numbers[i]);
}
```

Pointer arithmetic with an index:

```c
int *ptr = numbers;

for (int i = 0; i < size; i++)
{
    printf("%d\n", *(ptr + i));
}
```

Pointer-based traversal:

```c
int *end = numbers + size;

for (int *current = numbers; current < end; current++)
{
    printf("%d\n", *current);
}
```

Here, `numbers + size` points one position past the final array element. C permits forming and comparing this one-past-the-end pointer, but it must never be dereferenced.

## 6. Passing arrays to functions using pointers

Consider:

```c
void display_numbers(int numbers[], int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%d\n", numbers[i]);
    }
}
```

In a function parameter declaration, `int numbers[]` is adjusted to `int *numbers`. These declarations are equivalent as function parameters:

```c
void display(int numbers[], int size);
void display(int *numbers, int size);
```

The function receives a pointer to the first element. It does not receive a complete copy of the array, and it cannot infer the original array's element count from that pointer. Pass the length separately.

A pointer-based, read-only implementation:

```c
void display_numbers(const int *numbers, int size)
{
    const int *end = numbers + size;

    for (const int *current = numbers; current < end; current++)
    {
        printf("%d\n", *current);
    }
}
```

The `const` qualifier communicates that the function will not modify the elements through this pointer.

## 7. Pointer subtraction

C permits subtraction of two pointers that refer to elements of the same array object, or its one-past-the-end position.

```c
#include <stdio.h>
#include <stddef.h>

int main(void)
{
    int numbers[] = {10, 20, 30, 40, 50};

    int *first = &numbers[0];
    int *last = &numbers[4];

    ptrdiff_t distance = last - first;

    printf("Distance: %td elements\n", distance);

    return 0;
}
```

Output:

```text
Distance: 4 elements
```

The result is measured in elements, not bytes. The correct type for a pointer difference is `ptrdiff_t`, declared in `<stddef.h>`.

## 8. Arrays of structures and pointers

Our inventory uses a structure:

```c
struct Product
{
    int id;
    char name[50];
    int quantity;
};
```

We can create an array of product records:

```c
struct Product products[3];
struct Product *ptr = products;
```

Access the first product's ID:

```c
printf("%d\n", ptr->id);
```

Advance to the next product:

```c
ptr++;
printf("%d\n", ptr->id);
```

We can also write:

```c
printf("%d\n", (products + 1)->id);
```

The expression `products + 1` points to the second structure. The arrow operator accesses a member through a structure pointer.

## 9. Pointer safety rules

Pointer arithmetic is constrained by the array object to which the pointer belongs.

| Operation | Validity |
|---|---|
| Move within the same array | Valid |
| Form a pointer one past the final element | Valid |
| Dereference a pointer to an actual element | Valid |
| Dereference a one-past-the-end pointer | Invalid |
| Move before the first element | Undefined behaviour |
| Move beyond one-past-the-end | Undefined behaviour |
| Subtract pointers from unrelated arrays | Undefined behaviour |
| Add two pointers | Not permitted in C |

Example of an invalid operation:

```c
int numbers[] = {10, 20, 30};
int *ptr = numbers;

ptr += 5;
printf("%d\n", *ptr);
```

The pointer arithmetic itself has already moved outside the permitted range. Do not use this pattern.

**Engineering principle:** a pointer is not permission to access arbitrary memory. Pointer operations must respect the object and array to which the pointer refers.

## 10. Guided practical lab — Pointer-Based Inventory Analyzer

Build an interactive application that:

- Accepts product information from the user.
- Stores products in an array of structures.
- Traverses the array using pointers.
- Displays product records using pointer traversal.
- Calculates total inventory quantity.
- Searches for a product and returns a pointer to its record.
- Modifies product quantity through a pointer.
- Calculates the distance between two product pointers.

### Complete implementation

Create `inventory_pointer_analyzer.c`.

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <stddef.h>

#define MAX_PRODUCTS 50
#define MAX_QUANTITY 1000000

struct Product
{
    int id;
    char name[50];
    int quantity;
};

int read_line(const char *prompt, char buffer[], size_t size)
{
    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL)
    {
        return 0;
    }

    char *newline = strchr(buffer, '\n');

    if (newline != NULL)
    {
        *newline = '\0';
    }
    else
    {
        int character = getchar();

        if (character != '\n' && character != EOF)
        {
            while ((character = getchar()) != '\n' &&
                   character != EOF)
            {
                /* Discard excess input. */
            }

            return -1;
        }
    }

    return 1;
}

int read_integer(
    const char *prompt,
    int minimum,
    int maximum,
    int *value
)
{
    char buffer[128];

    while (1)
    {
        int status = read_line(prompt, buffer, sizeof(buffer));

        if (status == 0)
        {
            return 0;
        }

        if (status == -1)
        {
            printf("Input is too long. Try again.\n");
            continue;
        }

        char *end;
        errno = 0;

        long result = strtol(buffer, &end, 10);

        while (isspace((unsigned char)*end))
        {
            end++;
        }

        if (end == buffer ||
            *end != '\0' ||
            errno == ERANGE ||
            result < minimum ||
            result > maximum)
        {
            printf("Invalid input. Try again.\n");
            continue;
        }

        *value = (int)result;
        return 1;
    }
}

struct Product *find_product(
    struct Product *products,
    size_t count,
    int target_id
)
{
    struct Product *end = products + count;

    for (struct Product *current = products;
         current < end;
         current++)
    {
        if (current->id == target_id)
        {
            return current;
        }
    }

    return NULL;
}

void display_products(
    const struct Product *products,
    size_t count
)
{
    const struct Product *end = products + count;

    printf("\n=== INVENTORY RECORDS ===\n");

    for (const struct Product *current = products;
         current < end;
         current++)
    {
        printf("\n----------------------\n");
        printf("Product ID: %d\n", current->id);
        printf("Name: %s\n", current->name);
        printf("Quantity: %d\n", current->quantity);
    }
}

long long calculate_total_quantity(
    const struct Product *products,
    size_t count
)
{
    long long total = 0;
    const struct Product *end = products + count;

    for (const struct Product *current = products;
         current < end;
         current++)
    {
        total += current->quantity;
    }

    return total;
}

int increase_quantity(struct Product *product, int amount)
{
    if (product == NULL)
    {
        return 0;
    }

    if (amount > MAX_QUANTITY - product->quantity)
    {
        return 0;
    }

    product->quantity += amount;
    return 1;
}

int main(void)
{
    struct Product products[MAX_PRODUCTS];
    int product_count;

    if (!read_integer(
        "How many products do you want to register? ",
        1,
        MAX_PRODUCTS,
        &product_count
    ))
    {
        printf("\nInput ended.\n");
        return 1;
    }

    for (int i = 0; i < product_count; i++)
    {
        struct Product *current = products + i;

        printf("\nRegister product %d\n", i + 1);

        if (!read_integer(
            "Product ID: ",
            1,
            INT_MAX,
            &current->id
        ))
        {
            printf("\nInput ended.\n");
            return 1;
        }

        if (find_product(products, (size_t)i, current->id) != NULL)
        {
            printf("Duplicate product ID. Restart the program.\n");
            return 1;
        }

        while (1)
        {
            int status = read_line(
                "Product name: ",
                current->name,
                sizeof(current->name)
            );

            if (status == 0)
            {
                printf("\nInput ended.\n");
                return 1;
            }

            if (status == -1)
            {
                printf("Name is too long. Try again.\n");
                continue;
            }

            int has_content = 0;

            for (size_t j = 0; current->name[j] != '\0'; j++)
            {
                if (!isspace((unsigned char)current->name[j]))
                {
                    has_content = 1;
                    break;
                }
            }

            if (!has_content)
            {
                printf("Name cannot be empty.\n");
                continue;
            }

            break;
        }

        if (!read_integer(
            "Product quantity: ",
            0,
            MAX_QUANTITY,
            &current->quantity
        ))
        {
            printf("\nInput ended.\n");
            return 1;
        }
    }

    display_products(products, (size_t)product_count);

    long long total = calculate_total_quantity(
        products,
        (size_t)product_count
    );

    printf("\nTotal inventory quantity: %lld\n", total);

    int target_id;

    if (!read_integer(
        "\nEnter a product ID to search: ",
        1,
        INT_MAX,
        &target_id
    ))
    {
        printf("\nInput ended.\n");
        return 1;
    }

    struct Product *found = find_product(
        products,
        (size_t)product_count,
        target_id
    );

    if (found != NULL)
    {
        printf("\nProduct found:\n");
        printf("Name: %s\n", found->name);
        printf("Quantity: %d\n", found->quantity);

        int amount;

        if (!read_integer(
            "\nEnter quantity to add: ",
            1,
            MAX_QUANTITY,
            &amount
        ))
        {
            printf("\nInput ended.\n");
            return 1;
        }

        if (increase_quantity(found, amount))
        {
            printf("\nQuantity updated successfully.\n");
            printf("New quantity: %d\n", found->quantity);
        }
        else
        {
            printf("\nQuantity limit exceeded.\n");
        }
    }
    else
    {
        printf("\nProduct not found.\n");
    }

    if (product_count >= 2)
    {
        struct Product *first = &products[0];
        struct Product *last = &products[product_count - 1];

        ptrdiff_t distance = last - first;

        printf("\nPointer distance: %td elements\n", distance);
    }

    printf("\n=== FINAL INVENTORY ===\n");
    display_products(products, (size_t)product_count);

    return 0;
}
```

### Compile and run on Windows

```powershell
gcc -std=c17 -Wall -Wextra -Wpedantic inventory_pointer_analyzer.c -o inventory_pointer_analyzer.exe
.\inventory_pointer_analyzer.exe
```

### Example interaction

```text
How many products do you want to register? 2

Register product 1
Product ID: 1001
Product name: Gaming Laptop
Product quantity: 15

Register product 2
Product ID: 1002
Product name: Wireless Mouse
Product quantity: 40

=== INVENTORY RECORDS ===

Product ID: 1001
Name: Gaming Laptop
Quantity: 15

Product ID: 1002
Name: Wireless Mouse
Quantity: 40

Total inventory quantity: 55

Enter a product ID to search: 1002

Product found:
Name: Wireless Mouse
Quantity: 40

Enter quantity to add: 10

Quantity updated successfully.
New quantity: 50

Pointer distance: 1 elements
```

### Inspect the important expressions

**1. Accessing an array element through pointer arithmetic**

```c
struct Product *current = products + i;
```

**2. Accessing a structure member through a pointer**

```c
current->id
```

**3. Traversing an array using pointers**

```c
for (const struct Product *current = products;
     current < end;
     current++)
```

**4. Returning a pointer from a function**

```c
return current;
```

**5. Modifying the original structure through a pointer**

```c
product->quantity += amount;
```

**6. Calculating pointer distance**

```c
ptrdiff_t distance = last - first;
```

The application demonstrates how pointers let us work with elements of an array of structures without copying the complete records.

## 11. Independent exercises

Complete these independently rather than copying the guided implementation.

### Level A — Understanding pointer arithmetic

1. Create an integer array containing six elements. Print all elements using pointer arithmetic.
2. Create a pointer to the first element and advance it three positions.
3. Use pointer decrement to move backwards through an array.
4. Print the size of the pointed-to type using `sizeof`.
5. Explain the difference between `*ptr++` and `(*ptr)++`.

### Level B — Array and pointer relationships

6. Rewrite an array-indexing loop using pointer traversal.
7. Write a function that calculates the sum of an integer array using pointers.
8. Write a function that finds the largest array element using pointers.
9. Calculate the distance between two pointers within the same array.
10. Explain why a function receiving `int array[]` does not automatically know the array length.

### Level C — Structures and practical implementation

11. Create an array of five product structures.
12. Traverse the structures using a pointer.
13. Find a product by ID and return a pointer to the matching structure.
14. Modify the quantity of a product through its pointer.
15. Calculate the total quantity of all products using pointer traversal.

### Engineering challenge

Build a program that accepts ten products and allows the user to:

- Display all products using pointers.
- Find a product by ID.
- Increase or decrease a product's quantity.
- Calculate total inventory quantity.
- Display the first and last product.
- Calculate the distance between their pointers.

## 12. Day 13 assessment checklist

| Competency | Expected result |
|---|---|
| Array-to-pointer conversion | Explain how an array expression is used in pointer expressions |
| Pointer arithmetic | Navigate array elements correctly |
| Pointer scaling | Explain how `sizeof` affects pointer movement |
| Pointer traversal | Iterate without array indexing |
| Pointer subtraction | Calculate element distance correctly |
| Function parameters | Explain array parameter adjustment |
| Structures | Navigate arrays of structures |
| Pointer modification | Modify original records through pointers |
| Memory safety | Identify invalid pointer operations |

## 13. Connection to the Inventory Management System capstone

| Existing capability | Day 13 extension |
|---|---|
| Arrays | Traverse elements using pointers |
| Structures | Navigate product records through structure pointers |
| Functions | Pass pointers and return pointers to records |
| Searching | Return the address of a matching product |
| Input validation | Safely accept product data |
| Memory model | Reason about valid array ranges and pointer movement |

## 14. Phase III connection

Day 13 prepares you for:

- **Day 14:** Dynamic memory allocation.
- **Day 15:** Stack, heap, ownership, and memory safety.
- **Day 17:** Linked lists, stacks, and queues.
- **Day 18:** Hash tables and efficient lookup.

Understanding pointer arithmetic and pointer–array relationships makes these topics substantially easier to reason about.

## Completion rule

Publishing this lesson does not mean Day 13 is complete. Completion requires the learner to implement the practical application, attempt the independent exercises, and demonstrate the expected competencies.

---

## Lesson navigation

[← Day 12](../day-12/README.md) · [Day 14 →](../day-14/README.md)

---

## Lesson navigation

[← Day 12](../day-12/README.md) · [Day 14 →](../day-14/README.md)
