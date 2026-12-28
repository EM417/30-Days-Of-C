# Day 14 Exercises — Dynamic Memory Allocation

Complete these independently. Compile using C17 and enable compiler warnings.

## Level A — Allocation fundamentals

1. Allocate memory for five integers using `malloc()`.
2. Assign values to the allocated elements.
3. Print the elements.
4. Release the allocated memory.
5. Explain why checking for `NULL` is necessary.

## Level B — Allocation techniques

6. Allocate ten integers using `calloc()`. Observe their initial values.
7. Allocate memory for three integers and resize it to six using `realloc()`.
8. Explain why a temporary pointer should receive the result of `realloc()`.
9. Write a program that accepts the array size from the user.
10. Identify the memory leak in a deliberately incorrect program.

## Level C — Engineering

11. Create a dynamically allocated array of five product structures.
12. Accept product records from the user.
13. Display all products.
14. Release the allocated memory correctly.
15. Explain the difference between the pointer variable and the dynamically allocated object.

## Engineering challenge

Build a Dynamic Inventory Manager that:
- Accepts an initial product capacity.
- Allocates memory dynamically.
- Registers products.
- Displays product information.
- Calculates total quantity.
- Releases allocated memory safely.

## Submission expectations

For each exercise, retain:
- The C source file.
- Successful compilation using `gcc -std=c17 -Wall -Wextra -Wpedantic`.
- Sample input and output.
- A short explanation of allocation, ownership, and release.

Test allocation failure handling where practical. Never intentionally dereference invalid or freed memory outside a controlled debugging exercise.
