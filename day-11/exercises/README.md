# Day 11 Exercises — Pointers and Memory Addresses

Complete these independently. Compile your programs using C17 and enable compiler warnings.

## Core exercises

1. Declare an integer and a pointer to it. Print the value and address.
2. Modify an integer through a pointer and print the original variable.
3. Write a function that doubles an integer using a pointer.
4. Write a function that swaps two floating-point values.
5. Create a structure pointer for a product and update its price.
6. Write a function that receives a product pointer and increases its stock.
7. Create a null pointer and demonstrate how to check it safely.
8. Traverse an integer array using a pointer and a loop.

## Additional challenges

- Create a function that updates a product using its ID and a pointer to the product record.
- Write a function that receives two pointers and returns the larger pointed-to integer.
- Create a function that calculates the total quantity of two products through pointers.

## Submission expectations

For each exercise, retain:

- The C source file.
- A successful compilation using `-std=c17 -Wall -Wextra -Wpedantic`.
- A sample run or test input/output.
- A short explanation of the pointer operations used.

## Safety requirements

- Initialize pointer variables before using them.
- Do not dereference null pointers.
- Do not dereference pointers that do not refer to a live object.
- Do not use an object's address after that object's lifetime has ended.

Do not move into dynamic memory allocation yet. It is covered in later lessons.
