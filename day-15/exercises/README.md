# Day 15 Exercises — Memory Ownership and Safety

Complete these independently. Compile valid programs with C17 and warnings enabled.

## Level A — Memory lifetime

1. Explain the lifetime of a local variable.
2. Explain how the lifetime of dynamically allocated memory differs.
3. Identify the problem in a function that returns the address of a local variable.
4. Explain what a dangling pointer is.
5. Explain why setting a pointer to `NULL` after `free()` can be useful.

## Level B — Memory ownership

6. Write a function that allocates and returns an integer pointer.
7. Write a caller that receives and releases that allocation.
8. Identify a memory leak caused by overwriting a pointer.
9. Identify a double-free error.
10. Explain the difference between borrowing and owning a pointer.

## Level C — Structures and safety

11. Create a structure containing a dynamically allocated string.
12. Implement a function that creates the structure.
13. Implement a function that destroys it.
14. Copy the structure using a shallow copy and explain the problem.
15. Implement a deep-copy function.

## Engineering challenge

Build a Memory-Safe Product Manager that:
- Creates products dynamically.
- Stores product names dynamically.
- Displays product records.
- Supports deep copying.
- Releases every allocation.
- Has clear ownership rules.

## Submission expectations

For each exercise, retain:
- The C source file.
- Successful compilation using `gcc -std=c17 -Wall -Wextra -Wpedantic`.
- Sample input and output where applicable.
- A short explanation of allocation, ownership, and release.

Do not intentionally dereference invalid or freed memory. For unsafe patterns, explain the defect without executing the invalid operation.
