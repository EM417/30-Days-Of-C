# Day 28 — Independent Exercises

Complete these without copying the examples. Compile with warnings enabled and test both valid and invalid cases.

## Standard library

1. Copy a string and explain the destination-buffer requirement.
2. Use `memset()` to initialise an array.
3. Validate a product code using `ctype.h`.
4. Convert a numeric string using `strtol()` and detect invalid input.
5. Sort an array of integers using `qsort()`.
6. Search for a value in a sorted array using `bsearch()`.

## Function pointers and callbacks

7. Create a function pointer that can call either an addition or subtraction function.
8. Create a callback that identifies products with fewer than ten units.
9. Write one function that processes an array using a callback.
10. Create comparison functions for sorting products by ID and quantity.
11. Implement a generic processing function that accepts different processing behaviours.

## Variadic functions and integration

12. Write a variadic function that calculates the total of several integers.
13. Write a variadic function that calculates an average with a clearly defined argument-count contract.
14. Explain why variadic functions cannot automatically validate argument types.
15. Create a reusable utility module with a header and source file.
16. Integrate `qsort()` and `bsearch()` into your inventory application.
17. Design and implement an inventory processing interface using callbacks.

## Required test cases

- Empty arrays and null pointers where the function contract permits them.
- Strings that exactly fit a buffer and strings that exceed its capacity.
- Numeric strings with trailing characters and out-of-range values.
- Sorted and unsorted input for binary search.
- Duplicate values in sorting and searching.
- A null callback and a zero-element collection.
- Variadic calls with zero and several values, following your documented contract.

## Submission

For each exercise, include source code and a short note describing test cases and observed results. Explain any preconditions and ownership rules. Do not mark an exercise complete merely because it compiles.
