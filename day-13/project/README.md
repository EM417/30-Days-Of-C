# Day 13 Project — Pointer-Based Inventory Analyzer

## Objective

Build an interactive C application that uses pointer arithmetic to traverse and manipulate an array of product structures.

## Product data model

Each product contains:
- Product ID.
- Product name.
- Quantity.

## Required functionality

1. Accept a user-defined number of products, up to a capacity of 50.
2. Accept and validate each product's ID, name, and quantity.
3. Reject duplicate product IDs.
4. Display all records using pointer traversal.
5. Calculate total inventory quantity using pointer traversal.
6. Search for a product by ID and return a pointer to its record.
7. Increase a product's quantity by modifying the record through its pointer.
8. Calculate the distance between pointers to the first and last products.

## Engineering requirements

- Use C17.
- Compile with `gcc -std=c17 -Wall -Wextra -Wpedantic`.
- Use an array of structures.
- Use pointer arithmetic for element navigation.
- Use the structure pointer arrow operator to access members.
- Pass pointers to functions where appropriate.
- Return a pointer to the matching record from the search function.
- Use `ptrdiff_t` for pointer subtraction.
- Validate user input and enforce the defined quantity limit.
- Do not use dynamic memory allocation yet; that is introduced in Day 14.

## Acceptance checklist

- [ ] Accept a valid product count.
- [ ] Accept product records from the user.
- [ ] Reject invalid IDs and quantities.
- [ ] Reject duplicate IDs.
- [ ] Reject empty or oversized names.
- [ ] Display records through pointer traversal.
- [ ] Calculate total quantity through pointer traversal.
- [ ] Find a product and return its address.
- [ ] Modify quantity through a pointer.
- [ ] Calculate pointer distance within the same array.
- [ ] Compile without warnings.
- [ ] Explain why one-past-the-end pointers must not be dereferenced.

## Test scenarios

1. Register one product.
2. Register multiple products.
3. Enter a product name containing spaces.
4. Attempt to enter a duplicate ID.
5. Search for an existing ID.
6. Search for an ID that does not exist.
7. Enter invalid text where a number is expected.
8. Enter an empty or oversized name.
9. Test the maximum product count.
10. Attempt to increase a quantity beyond the configured limit.

## Suggested extensions

- Add a function to decrease quantity safely.
- Find the product with the largest quantity.
- Calculate average inventory quantity.
- Add pointer-based sorting in a later lesson.
- Introduce dynamic storage only after studying Day 14.
