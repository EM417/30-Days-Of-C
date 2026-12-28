# Inventory Management System — Test Plan

## Purpose

Record a repeatable verification plan for the integrated Inventory Management System.

## Test environment

- Operating system: record the actual environment.
- Compiler and version: record the actual compiler.
- C language standard: C17.
- Build flags: record warning and sanitizer flags used.
- Test data: use isolated temporary files and documented sample records.

## Test case record

For every test, record:

| Field | Description |
|---|---|
| Test ID | Unique identifier |
| Test level | Unit, integration, system, or regression |
| Component | Function or module under test |
| Preconditions | Required initial state |
| Input | Values or actions supplied |
| Expected result | Required behaviour |
| Actual result | Observed behaviour |
| Status | Pass, fail, blocked, or not run |
| Notes | Defect reference or relevant details |

## Minimum scenarios

1. Register a valid product.
2. Reject a product with an invalid ID.
3. Reject a duplicate ID.
4. Find an existing product.
5. Report a missing product.
6. Update a product quantity.
7. Delete an existing product.
8. Handle deletion from an empty inventory.
9. Save and reload records.
10. Handle a missing or malformed data file.
11. Handle allocation failure where it can be injected.
12. Run a complete register-save-restart-search workflow.

## Memory-safety checks

Where supported, build and run tests with AddressSanitizer and UndefinedBehaviorSanitizer. Record the exact compiler command and runtime result. A clean run means only that no supported defect was detected on the executed paths.

## Exit criteria

- All required test cases have a recorded status.
- Critical failures have been fixed or explicitly documented.
- Regression tests pass after fixes.
- Known limitations are documented.
- The test report is reviewed before capstone completion.
