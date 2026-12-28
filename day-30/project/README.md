# Inventory Management System — Capstone Specification

## 1. Purpose

Build a modular command-line Inventory Management System in C. The system is the practical integration project for the 30-day C programme. This document defines the intended first version; it does not claim that the application has already been implemented.

## 2. Core capabilities

The first version should support:

1. Registering products.
2. Listing all products and viewing one product.
3. Finding a product by unique ID.
4. Updating product details and stock quantity.
5. Deleting a product.
6. Rejecting duplicate IDs and invalid product data.
7. Saving records to persistent storage and loading them on startup.
8. Reporting product count, total quantity, low-stock count, and inventory value.
9. Sorting by at least one documented field; additional sort options can be added incrementally.

## 3. Product data

Each product contains:

- Positive unique integer ID.
- Bounded, non-empty name.
- Non-negative integer quantity.
- Finite, non-negative unit price.
- Bounded category string.

Define maximum lengths and numeric ranges. Validate null termination before calling string functions on fixed-size arrays. Decide whether prices use integer minor units or floating-point; integer minor units are recommended when exact currency arithmetic is required.

## 4. Quality requirements

- Compile as C17 with strong warnings enabled.
- Separate interface, business logic, storage, and statistics.
- Check input conversion and range errors.
- Check allocation and file-operation failures.
- Define memory ownership and cleanup responsibilities.
- Reject malformed persisted data rather than silently accepting corruption.
- Include repeatable tests and a test report.
- Provide build, run, and usage instructions.

## 5. Suggested module responsibilities

| Module | Responsibility |
|---|---|
| `main.c` | Menu and application orchestration |
| `input.c` | Safe line input and conversion |
| `product.c` | Product construction and validation |
| `inventory.c` | Add, find, update, delete, list, sort |
| `storage.c` | Load/save and persistence validation |
| `statistics.c` | Inventory metrics |

Keep public declarations in matching headers under `include/`. Prefer opaque data types when they materially protect invariants; a transparent structure is acceptable during an early learning iteration if its limitations are documented.

## 6. Application lifecycle

1. Initialize application state.
2. Load persistent records, distinguishing a missing first-run file from corruption and I/O errors.
3. Present the menu and validate each command.
4. Perform operations through the inventory service.
5. Save changes at a documented point and report failures.
6. Release all owned resources before exit.

## 7. Suggested implementation sequence

1. Define product fields, limits, and validation.
2. Implement and test product operations.
3. Implement inventory storage and operations.
4. Add safe input handling and the menu.
5. Add persistence and failure handling.
6. Add statistics and sorting.
7. Integrate modules and run regression tests.
8. Write documentation and prepare a demonstration.

Do not write the whole application in one pass. Each step should compile and have a clear test.

## 8. Out of scope for the first version

Authentication, multi-user collaboration, network access, database integration, graphical UI, barcode hardware, and cloud deployment are future extensions—not requirements for this capstone.

## 9. Acceptance evidence

The project is ready for final assessment only when the required workflows work, persisted changes survive restart, invalid input is handled safely, tests have recorded results, and documentation matches the actual implementation. Use [final-assessment.md](final-assessment.md) as the assessment rubric.
