# Day 21 Project — Defensive Inventory Operations

## Objective

Strengthen the Inventory Management System by making its operations validate assumptions, report failures explicitly, and preserve valid state when an operation fails.

## Scope

Apply defensive programming to the product and storage modules already developed in earlier days. Do not redesign the entire application.

## Functional requirements

1. Validate product identifiers, names, and quantities.
2. Reject null pointers where a valid object is required.
3. Validate array indexes and capacity before access or insertion.
4. Detect arithmetic overflow before updating stock totals.
5. Check allocation and reallocation results.
6. Check file-opening, reading, writing, and closing results.
7. Return explicit status codes from operations that can fail.
8. Ensure a failed operation does not leave a product partially updated.
9. Release every resource acquired by a function on all applicable exit paths.

## Suggested API contract

Use a function with a clear success/failure contract, for example:

```c
int product_add_stock(struct Product *product, int amount);
```

Define the contract before implementation:

- Return success only when the operation has completed.
- Reject a null product pointer.
- Reject invalid existing or requested quantities.
- Detect overflow before changing the product.
- Leave the product unchanged when returning failure.

You may choose different status values, but document them consistently.

## Engineering tasks

### Task 1 — Audit

Review the existing inventory code. Record assumptions about pointers, input, array bounds, arithmetic, memory, and files.

### Task 2 — Define contracts

For each public function, document:
- Accepted inputs.
- Preconditions.
- Success result.
- Failure result.
- Whether the function changes caller-owned data.
- Who owns and releases any allocated memory.

### Task 3 — Implement checks

Add validation and status reporting to product operations, dynamic storage, and persistence.

### Task 4 — Test failure paths

Test null pointers, invalid values, capacity boundaries, overflow boundaries, missing files, and allocation failures where practical.

### Task 5 — Review cleanup

Trace every path after acquiring memory or opening a file. Confirm that resources are released exactly once.

## Acceptance criteria

- [ ] Invalid product data is rejected.
- [ ] Stock arithmetic cannot invoke signed integer overflow.
- [ ] Failed updates leave the original product unchanged.
- [ ] Allocation-size multiplication is checked.
- [ ] Failed `realloc` does not lose the original allocation.
- [ ] File operations are checked and report useful errors.
- [ ] Cleanup is correct on success and failure paths.
- [ ] Status codes and function contracts are documented.
- [ ] The program compiles under C17 with useful warnings enabled.

## Suggested build command

With GCC:

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -g *.c -o inventory
```

For a multi-file project, compile the relevant source files together or use the Makefile introduced in Day 22. Adjust the command to avoid compiling multiple files that each define `main`.

## Deliverables

1. Updated source files for defensive product and storage operations.
2. A short test log showing normal, invalid, and boundary cases.
3. A brief engineering note explaining the most important failure paths and ownership decisions.

**Reminder:** Publishing the Day 21 lesson does not mean the practical project has been completed.
