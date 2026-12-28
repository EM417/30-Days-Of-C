# Day 13 Exercises — Pointer Arithmetic and Pointer–Array Relationships

Complete these independently. Compile with C17 and enable compiler warnings.

## Level A — Understanding pointer arithmetic

1. Create an integer array containing six elements. Print all elements using pointer arithmetic.
2. Create a pointer to the first element and advance it three positions.
3. Use pointer decrement to move backwards through an array.
4. Print the size of the pointed-to type using `sizeof`.
5. Explain the difference between `*ptr++` and `(*ptr)++`.

## Level B — Array and pointer relationships

6. Rewrite an array-indexing loop using pointer traversal.
7. Write a function that calculates the sum of an integer array using pointers.
8. Write a function that finds the largest array element using pointers.
9. Calculate the distance between two pointers within the same array.
10. Explain why a function receiving `int array[]` does not automatically know the array length.

## Level C — Structures and practical implementation

11. Create an array of five product structures.
12. Traverse the structures using a pointer.
13. Find a product by ID and return a pointer to the matching structure.
14. Modify the quantity of a product through its pointer.
15. Calculate the total quantity of all products using pointer traversal.

## Engineering challenge

Build a program that accepts ten products and allows the user to:
- Display all products using pointers.
- Find a product by ID.
- Increase or decrease a product's quantity.
- Calculate total inventory quantity.
- Display the first and last product.
- Calculate the distance between their pointers.

## Submission expectations

For each exercise, retain:
- The C source file.
- Successful compilation using `gcc -std=c17 -Wall -Wextra -Wpedantic`.
- Sample input and output.
- A short explanation of the pointer operations and any relevant safety constraints.

For the integrated application, test valid input, invalid numeric input, duplicate IDs, missing products, empty names, maximum product count, and quantity limits.
