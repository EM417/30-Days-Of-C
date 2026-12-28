# Day 24 Project — Design an Encapsulated Inventory Module

## Objective

Design and implement a small Inventory ADT whose internal representation is hidden from the application that uses it.

This project is a module-design exercise. It is not yet the full capstone inventory application.

## Required public interface

Create `inventory.h` with an opaque declaration:

```c
typedef struct Inventory Inventory;
```

Provide operations with clearly documented contracts for:

- Creating an inventory with a chosen capacity.
- Destroying an inventory and releasing its owned resources.
- Adding a product using ID, name, quantity, and price.
- Finding a product by ID.
- Removing a product by ID.
- Returning the current number of products.

You may choose the exact function signatures, but explain how each function reports failure and how returned data is made available to the caller.

## Implementation requirements

- Define the complete `struct Inventory` only in `inventory.c`.
- Keep implementation helpers private with file-scope `static` where appropriate.
- Reject invalid product IDs, empty names, negative quantities, and negative prices.
- Reject duplicate product IDs.
- Enforce the inventory capacity.
- Check allocation results.
- Define clear ownership rules for the inventory and any returned product data.
- Ensure destruction releases all memory owned by the inventory.

A fixed-capacity array is acceptable for this exercise. The point is to hide the representation behind the interface, not to select the most advanced data structure.

## Suggested structure

```text
day-24/project/
├── README.md
├── inventory.h
├── inventory.c
└── main.c
```

## Build and test

Compile all implementation files together using C17 and warnings:

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic main.c inventory.c -o inventory_demo
./inventory_demo
```

Test at least:

1. Creating an inventory with a valid capacity.
2. Creating an inventory with an invalid capacity.
3. Adding a valid product.
4. Rejecting a duplicate product ID.
5. Rejecting invalid product data.
6. Finding an existing ID and a missing ID.
7. Removing an existing ID and a missing ID.
8. Adding products until capacity is reached.
9. Destroying the inventory.

## Deliverables

- `inventory.h` with the public interface and contract comments.
- `inventory.c` with the private representation and implementation.
- `main.c` demonstrating use through the public interface only.
- A short design note explaining the ownership contract and why the representation is hidden.

## Review questions

- Can `main.c` access the inventory's internal fields? Why not?
- If the internal array is replaced by a linked list, what should happen to `main.c`?
- Who owns the inventory returned by the creation function?
- What happens to all owned resources when the inventory is destroyed?
