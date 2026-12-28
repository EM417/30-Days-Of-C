# Day 10 Exercises — Structures, Enumerations and Unions

Complete the exercises independently. Write and compile a small program for each exercise where appropriate. Use C17 and compile with warnings enabled.

## Core exercises

1. Define a `struct Student` with an ID, name, and score. Create and display one student.
2. Define a `struct Product` with ID, name, quantity, and price. Initialize it using designated initializers.
3. Change the quantity of an existing product and print the updated record.
4. Create an array of five products and display all five using a loop.
5. Write a function that receives a product by value and displays it.
6. Write a function that receives a pointer to a product and updates its quantity. Explain why the caller's object changes.
7. Define an enum for four order statuses and print a readable label for each status.
8. Create a union that can store an integer or a floating-point value. Demonstrate that its members share storage.
9. Create a tagged union for integer and decimal values. Check the tag before reading the corresponding union member.
10. Extend the inventory lab to count products in a selected category.

## Additional challenges

- Reject duplicate product IDs during registration.
- Count how many products have zero stock.
- Find the most expensive product.
- Find the product with the highest quantity.
- Update a product's quantity using its ID.
- Add a function that displays a product category as a readable string rather than a numeric code.

## Submission expectations

For each exercise, retain:

- The C source file.
- A successful compilation using `-std=c17 -Wall -Wextra -Wpedantic`.
- A sample run or test input/output.
- A short explanation of the concept demonstrated.

Do not move to dynamic allocation or linked data structures yet; those are later topics in this programme.
