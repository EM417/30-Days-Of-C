# Day 21 — Independent Exercises

Complete these exercises without copying the guided examples line by line. Write, compile, run, and test your own solutions.

## Exercise 1 — Classify errors

For each situation, identify whether it is a compile-time, link-time, runtime, or logical error:

1. A semicolon is missing.
2. A declared function is called but no definition is linked.
3. A file cannot be opened.
4. A stock total is calculated using subtraction instead of addition.

Explain why each belongs to its category.

## Exercise 2 — Validate a quantity

Write a program that accepts an integer quantity and rejects negative values. Test valid input, zero, negative input, and non-numeric input.

## Exercise 3 — Parse a complete line

Use `fgets` and `strtol` to read an integer. Reject:
- Empty input.
- Text with no digits.
- A number outside the range of `int`.
- A valid number followed by unexpected characters.
- An overlong input line.

## Exercise 4 — Define status codes

Write a function that calculates the difference between available stock and requested stock. Return failure if either input is negative or requested stock exceeds available stock. Use an output parameter for the result.

## Exercise 5 — Validate a product

Create a `struct Product` with an ID, name buffer, and quantity. Write a validation function that rejects a null pointer, invalid ID, negative quantity, empty name, or a name buffer without a null terminator.

## Exercise 6 — Prevent overflow

Write a function that adds two nonnegative integers. Check whether the operation would exceed `INT_MAX` before performing the addition.

## Exercise 7 — Safe allocation

Allocate an array for a user-selected number of products. Reject zero or excessive capacity, check the allocation-size multiplication, and handle allocation failure.

## Exercise 8 — Safe resizing

Create a dynamic integer array, populate it, and resize it using `realloc`. Use a temporary pointer. Demonstrate that the original pointer remains available if resizing fails.

## Exercise 9 — File error reporting

Attempt to open a file that does not exist. Check the return value and use `perror` to report the failure. Explain why the return value must be checked first.

## Exercise 10 — Cleanup paths

Write a function that opens a file and allocates a buffer. Make sure both resources are released if either operation after acquisition fails.

## Exercise 11 — Failure must not modify data

Write a stock-update function that leaves the product unchanged whenever validation or overflow checks fail. Test the product before and after failed calls.

## Exercise 12 — Defensive review

Review one of your earlier inventory programs. Identify at least five assumptions that could fail. Add checks, document the function contracts, and test both normal and failure paths.

## Submission checklist

- [ ] Each program compiles with C17 warnings enabled.
- [ ] Normal cases are tested.
- [ ] Invalid and boundary cases are tested.
- [ ] Failure paths do not leave partially modified data.
- [ ] Allocated memory and open files are released.
- [ ] You can explain why each defensive check exists.
