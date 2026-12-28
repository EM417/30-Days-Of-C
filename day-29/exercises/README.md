# Day 29 — Independent Exercises

Complete these exercises without copying the examples. Compile with warnings enabled and record expected and actual results.

## Testing fundamentals

1. Write a unit test for a product validation function.
2. Test the minimum and maximum accepted product quantities.
3. Test duplicate product IDs.
4. Write a test for a search function when the product does not exist.
5. Test deletion from an empty inventory.
6. Explain the difference between unit and integration testing.
7. Create a regression test for a previously implemented inventory feature.

## Memory safety

8. Find and correct a buffer overflow.
9. Find and correct a memory leak.
10. Explain why a pointer must not be used after its allocation is freed.
11. Test allocation failure handling using an injectable allocation wrapper.
12. Run ASan against a deliberately defective example in an isolated test.
13. Run UBSan against a suitable undefined-behaviour example.
14. Explain why a successful sanitizer run does not prove a program is defect-free.

## Persistence and integration

15. Test a file containing malformed records.
16. Test saving and loading an inventory.
17. Produce an integration test that creates a product, stores it, reloads it, and verifies its fields.
18. Produce a test report listing test cases, expected results, actual results, and status.

## Required test categories

Include normal inputs, boundary values, invalid inputs, empty collections, duplicate records, missing files, malformed files, and allocation or I/O failure paths where they can be tested safely.

## Submission

For each exercise, include source code and a short note describing the test cases and observed results. Explain relevant preconditions and ownership rules. Do not mark an exercise complete merely because it compiles.
