# Day 11 — Pointers and Memory Addresses in C

## Learning objectives

By the end of this lesson, you should be able to:

1. Explain what a memory address represents.
2. Define and declare pointer variables.
3. Use the address-of operator `&`.
4. Use the dereference operator `*`.
5. Read and modify a variable through a pointer.
6. Pass pointers to functions.
7. Explain why pointers are useful for modifying original values.
8. Use pointers with structures.
9. Recognize null, uninitialized, and dangling pointers.
10. Understand the introductory relationship between pointers and arrays.

## 1. Understanding memory

Consider:

```c
int quantity = 25;
```

The program creates an integer object named `quantity` and stores the value `25` in it. That object occupies memory and has an address.

A pointer is a variable that stores an address. An ordinary integer variable stores an integer value; a pointer variable stores the address of an object.

Addresses shown by a program depend on the execution and environment. Any address used in a diagram or explanation is illustrative, not guaranteed.

## 2. Declaring a pointer

```c
int quantity = 25;
int *quantity_pointer;
```

The declaration `int *quantity_pointer;` declares a pointer to an integer.

Other examples:

```c
char *name_pointer;
double *price_pointer;
float *measurement_pointer;
```

The pointed-to type matters. An `int *` points to an integer object; a `double *` points to a double object.

The asterisk has two related but distinct uses:

```c
int *pointer;       /* Declare a pointer. */
*pointer = 50;      /* Dereference the pointer. */
```

## 3. The address-of operator

The address-of operator `&` obtains the address of an object.

```c
#include <stdio.h>

int main(void)
{
    int quantity = 25;

    printf("Value: %d\n", quantity);
    printf("Address: %p\n", (void *)&quantity);

    return 0;
}
```

The expression `&quantity` obtains the address of `quantity`. The `%p` format specifier displays a pointer value; the cast to `void *` is used for the standard `printf` representation.

## 4. Connecting a pointer to a variable

```c
#include <stdio.h>

int main(void)
{
    int quantity = 25;
    int *quantity_pointer = &quantity;

    printf("Quantity: %d\n", quantity);
    printf("Address of quantity: %p\n", (void *)&quantity);
    printf("Pointer value: %p\n", (void *)quantity_pointer);

    return 0;
}
```

The statement `int *quantity_pointer = &quantity;` declares a pointer to an integer and stores the address of `quantity` in it. The pointer now refers to the original integer object.

## 5. The dereference operator

Dereferencing accesses the object designated by the address stored in a pointer.

```c
#include <stdio.h>

int main(void)
{
    int quantity = 25;
    int *quantity_pointer = &quantity;

    printf("Original value: %d\n", quantity);
    printf("Value through pointer: %d\n", *quantity_pointer);

    *quantity_pointer = 50;

    printf("Updated original value: %d\n", quantity);

    return 0;
}
```

Both `quantity` and `*quantity_pointer` refer to the same underlying integer object. Assigning through the pointer changes that object.

## 6. Pointers and functions

C passes function arguments by value. A function parameter receives a copy of the argument. If you want a function to modify an object belonging to its caller, pass a pointer to that object.

```c
#include <stdio.h>

void change_quantity(int *quantity)
{
    *quantity = 100;
}

int main(void)
{
    int stock = 25;

    change_quantity(&stock);

    printf("Updated stock: %d\n", stock);

    return 0;
}
```

The caller passes `&stock`. The function receives that address and uses `*quantity` to modify the original object.

## 7. Swapping values through pointers

```c
#include <stdio.h>

void swap_values(int *first, int *second)
{
    int temporary = *first;

    *first = *second;
    *second = temporary;
}

int main(void)
{
    int product_a = 15;
    int product_b = 40;

    swap_values(&product_a, &product_b);

    printf("Product A: %d\n", product_a);
    printf("Product B: %d\n", product_b);

    return 0;
}
```

The function receives two addresses and modifies both original integer objects. The temporary variable preserves the first value while the assignments take place.

## 8. Pointers and structures

A pointer can refer to a structure object:

```c
struct Product
{
    int id;
    char name[50];
    int quantity;
    double price;
};

struct Product laptop = {
    .id = 1001,
    .name = "Gaming Laptop",
    .quantity = 15,
    .price = 750.50
};

struct Product *product_pointer = &laptop;
```

Use the arrow operator `->` to access a member through a structure pointer:

```c
product_pointer->quantity = 30;
```

This is equivalent to:

```c
(*product_pointer).quantity = 30;
```

The parentheses matter because the member-access operator has higher precedence than unary dereference.

## 9. Null, uninitialized, and dangling pointers

A null pointer represents a pointer that does not currently point to an object.

```c
int *pointer = NULL;

if (pointer != NULL)
{
    printf("%d\n", *pointer);
}
```

Do not dereference a null pointer.

Three important cases:

| Situation | Explanation |
|---|---|
| Uninitialized pointer | Has an indeterminate value because it was not initialized. |
| Null pointer | Explicitly represents no object; it cannot be dereferenced. |
| Dangling pointer | Retains an address after the pointed-to object's lifetime has ended. |

This is invalid:

```c
int *pointer;
*pointer = 20;  /* Undefined behavior: pointer is uninitialized. */
```

A pointer must refer to a valid object before it is dereferenced. Object lifetime and memory ownership will be studied more deeply in Days 13–15.

## 10. Introduction to pointers and arrays

Arrays and pointers are closely related in C. In most expressions, an array expression is converted to a pointer to its first element.

```c
#include <stdio.h>

int main(void)
{
    int quantities[3] = {10, 20, 30};
    int *pointer = quantities;

    printf("%d\n", *pointer);
    printf("%d\n", *(pointer + 1));
    printf("%d\n", *(pointer + 2));

    return 0;
}
```

The pointer refers to the first element. Pointer arithmetic and the detailed relationship between arrays and pointers are explored in Day 13.

## 11. Guided practical lab — inventory pointer operations

Create `inventory_pointers.c`. The objective is to build functions that modify inventory values through pointers.

```c
#include <stdio.h>

struct Product
{
    int id;
    char name[50];
    int quantity;
    double price;
};

void update_quantity(struct Product *product, int new_quantity)
{
    product->quantity = new_quantity;
}

void increase_quantity(struct Product *product, int amount)
{
    product->quantity += amount;
}

void swap_quantities(int *first, int *second)
{
    int temporary = *first;

    *first = *second;
    *second = temporary;
}

void display_product(const struct Product *product)
{
    printf("\nProduct ID: %d\n", product->id);
    printf("Name: %s\n", product->name);
    printf("Quantity: %d\n", product->quantity);
    printf("Price: %.2f\n", product->price);
}

int main(void)
{
    struct Product laptop = {
        .id = 1001,
        .name = "Laptop",
        .quantity = 15,
        .price = 750.50
    };

    struct Product mouse = {
        .id = 1002,
        .name = "Mouse",
        .quantity = 40,
        .price = 18.75
    };

    printf("--- ORIGINAL INVENTORY ---\n");

    display_product(&laptop);
    display_product(&mouse);

    update_quantity(&laptop, 25);
    increase_quantity(&mouse, 10);

    swap_quantities(&laptop.quantity, &mouse.quantity);

    printf("\n--- UPDATED INVENTORY ---\n");

    display_product(&laptop);
    display_product(&mouse);

    return 0;
}
```

Compile with GCC:

```powershell
gcc -std=c17 -Wall -Wextra -Wpedantic inventory_pointers.c -o inventory_pointers.exe
.\inventory_pointers.exe
```

### What the lab demonstrates

| Function | Pointer concept |
|---|---|
| `update_quantity` | Modifies a structure through a pointer |
| `increase_quantity` | Reads and modifies a pointed-to member |
| `swap_quantities` | Modifies two original integers |
| `display_product` | Reads a structure through a pointer to const |

The parameter `const struct Product *product` allows the function to read the product but not modify its members through that pointer.

## 12. Independent exercises

Complete these independently.

1. Declare an integer and a pointer to it. Print the value and address.
2. Modify an integer through a pointer and print the original variable.
3. Write a function that doubles an integer using a pointer.
4. Write a function that swaps two floating-point values.
5. Create a structure pointer for a product and update its price.
6. Write a function that receives a product pointer and increases its stock.
7. Create a null pointer and demonstrate how to check it safely.
8. Traverse an integer array using a pointer and a loop.

### Additional challenges

- Create a function that updates a product using its ID and a pointer to the product record.
- Write a function that receives two pointers and returns the larger pointed-to integer.
- Create a function that calculates the total quantity of two products through pointers.

## 13. Connection to the inventory capstone

| Day 10 | Day 11 |
|---|---|
| `struct Product` | `struct Product *` |
| Direct member access with `.` | Pointer member access with `->` |
| Structure passed by value | Structure accessed through a pointer |
| Direct variable modification | Indirect modification through a pointer |

This is a foundational step toward dynamic data structures and memory management.

## Assessment checklist

- [ ] Explain what a pointer stores.
- [ ] Declare pointers of different types.
- [ ] Obtain a variable's address using `&`.
- [ ] Read a value through `*`.
- [ ] Modify an original variable through a pointer.
- [ ] Explain passing a value versus passing an address.
- [ ] Swap two variables using pointers.
- [ ] Access structure members using `->`.
- [ ] Explain null, uninitialized, and dangling pointers.
- [ ] Complete the inventory pointer operations lab.

**Completion rule:** publishing this lesson is not completion. Day 11 is complete only after the learner implements the lab, attempts the exercises, and demonstrates the expected competencies.

---

## Lesson navigation

[← Day 10](../day-10/README.md) · [Day 12 →](../day-12/README.md)
