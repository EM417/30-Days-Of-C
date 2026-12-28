# Day 29 Project — Inventory System Integration Test Suite

## Objective

Create a repeatable test suite that verifies the Inventory Management System at function, module, and application level.

## Scope

The suite should verify:

1. Product registration.
2. Product ID uniqueness.
3. Product search.
4. Product updates.
5. Product deletion.
6. Sorting.
7. Memory allocation and release.
8. File saving and loading.
9. Invalid input handling.
10. Error reporting.

## Suggested test modules

- `test_product.c`: product creation and validation.
- `test_inventory.c`: insertion, search, update, deletion, and sorting.
- `test_storage.c`: persistence, malformed data, and I/O failures.
- `test_integration.c`: end-to-end workflows across modules.

The test files are a design target. Connect them to the actual capstone module interfaces rather than inventing replacement production implementations.

## Engineering requirements

- Separate test logic from application logic.
- Make test results reproducible.
- Test successful and unsuccessful operations.
- Use assertions for internal invariants, not untrusted-input validation.
- Use runtime validation for user input.
- Run memory-safety tools where supported.
- Document defects and their resolutions.
- Clean up temporary files and allocated resources.

## Test plan

Use [test_plan.md](test_plan.md) to record test cases, preconditions, steps, expected results, actual results, and status.

## Acceptance criteria

- Each major module has focused tests.
- Cross-module workflows have integration tests.
- Important user workflows have system-level tests.
- Existing tests are rerun after changes.
- Boundary and invalid-input cases are represented.
- The application has been exercised with memory-safety tools where supported.
- A test report describes coverage, failures, fixes, and remaining limitations.
