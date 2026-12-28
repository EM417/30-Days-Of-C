# Day 15 Project — Memory-Safe Product Manager

## Objective

Build a product manager that owns and releases dynamically allocated product objects and product names safely.

## Product data model

Each product contains:
- Product ID.
- Dynamically allocated product name.
- Quantity.

## Required functionality

1. Create a product dynamically.
2. Allocate memory for its name separately.
3. Validate allocation success.
4. Display product information without taking ownership.
5. Clone a product using a deep copy.
6. Destroy a product and release all memory it owns.
7. Ensure every successful allocation is released exactly once.

## Ownership contract

- A product owns its dynamically allocated name.
- The creator returns ownership of a successfully created product to the caller.
- The display function borrows a pointer and must not free it.
- The clone function returns a new independently owned product.
- The caller must destroy every product it owns.
- A destroy operation releases the name and the product object.

## Engineering requirements

- Use C17.
- Check every allocation against `NULL`.
- Do not return the address of an automatic local variable.
- Do not access an object after its lifetime ends.
- Avoid shallow copies when the structure owns pointer members.
- Release each allocation exactly once.
- Compile with `gcc -std=c17 -Wall -Wextra -Wpedantic`.

## Acceptance checklist

- [ ] Create a product with a dynamically allocated name.
- [ ] Reject invalid input arguments.
- [ ] Handle allocation failure for the product object.
- [ ] Handle allocation failure for the product name.
- [ ] Display a product without releasing it.
- [ ] Clone a product with independent name storage.
- [ ] Destroy the original product.
- [ ] Destroy the cloned product.
- [ ] Explain the ownership contract.
- [ ] Explain why a shallow copy would be unsafe.

## Test scenarios

1. Create and display one product.
2. Clone a product and display both objects.
3. Verify that changing the clone's name does not change the original.
4. Destroy the original and continue using the clone.
5. Destroy both objects.
6. Review every error path and confirm that previously allocated memory is released.

## Suggested extensions

- Store several products in a dynamically allocated array of pointers.
- Implement a function that destroys the entire collection.
- Add product-name replacement with safe allocation and cleanup.
- Document ownership contracts in function declarations.
