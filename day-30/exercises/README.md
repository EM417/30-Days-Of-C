# Day 30 — Independent Engineering Exercises

These exercises consolidate the programme and prepare the Inventory Management System capstone. Complete them in your own words and code. Do not treat the suggested design as a finished implementation.

## Exercise 1 — Product contract
Write a concise product contract for the Inventory Management System. List its users, primary purpose, in-scope features, and at least five explicit non-goals.

## Exercise 2 — Domain validation
Define a `Product` structure containing ID, name, quantity, unit price, and category. Implement a validation function. Check pointer validity, bounded string termination, non-empty text, positive ID, non-negative quantity, and finite non-negative price.

## Exercise 3 — Interface design
Write the function declarations for adding, finding, updating, deleting, and listing products. For each function, explain its inputs, return value, and whether it modifies the inventory.

## Exercise 4 — Ownership contract
Document who owns the inventory array or linked list, who may modify it, and which function releases it. Explain how your design prevents leaks, double frees, and dangling pointers.

## Exercise 5 — Input boundary cases
Create a test table for empty input, whitespace-only names, excessively long names, alphabetic input where a number is expected, negative quantity, and values outside the supported numeric range.

## Exercise 6 — Persistence format
Design a record format. Explain how strings are represented, how malformed records are detected, and how the format can be versioned. State whether it is text or binary and why.

## Exercise 7 — Failure handling
List possible failures during startup, allocation, product insertion, file reading, file writing, and shutdown. Define what the application should report and whether it can safely continue.

## Exercise 8 — Module integration
Draw the module dependency diagram. Identify which module owns each business rule and which modules are allowed to call it.

## Exercise 9 — Test plan
Write unit, boundary, integration, persistence, and memory-safety tests. Include expected results, not only test names.

## Exercise 10 — Build system
Extend the starter Makefile with a test target and a clean target. Explain the purpose of compiler warnings and why header dependencies matter.

## Exercise 11 — Performance review
Identify the time complexity of product lookup, insertion, deletion, and sorting in your chosen data structure. Explain one possible optimization and its trade-off.

## Exercise 12 — Demonstration and retrospective
Prepare a repeatable demonstration using three products. After the demonstration, write a short retrospective: what works, what remains incomplete, what defects were found, and what you would improve next.

## Submission expectations

For each exercise, provide the reasoning and, where requested, working C code. Record test evidence. If an exercise depends on a design decision, document the decision and its trade-off rather than silently assuming it.
