# Day 28 Project — Inventory Utility Toolkit

## Objective

Create a reusable C module that provides common utility operations for the Inventory Management System.

## Functional requirements

The toolkit should support:

- Product-name validation and normalisation.
- Product-code validation.
- Sorting by product ID, name, or quantity.
- Searching a correctly sorted product array.
- Applying a callback to each product.
- A variadic integer total function with an explicit count and overflow handling.

## Engineering requirements

- Keep public declarations in `inventory_utils.h`.
- Keep implementations in `inventory_utils.c`.
- Keep application interaction in `main.c`.
- Validate pointers and array sizes.
- Document the ordering required by each search operation.
- Do not modify input strings beyond their available capacity.
- Avoid subtraction-based comparators that can overflow.
- Return status values when an operation can fail.
- State whether each function borrows, modifies, or owns memory.

## Starter interface

The header and implementation files provide a starter module. Extend the API with additional comparators and validation functions, then write tests for each operation.

## Build

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow main.c inventory_utils.c -o inventory_toolkit
```

## Acceptance criteria

- Products can be sorted by ID and quantity.
- Binary search is performed only on an array sorted by the matching comparator.
- A callback can process each product without duplicating traversal logic.
- Invalid pointers and invalid inputs are handled according to documented contracts.
- The project compiles with warnings enabled and includes a test report.
