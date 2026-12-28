# Day 30 — Capstone Completion and Documentation

## Mission

Today consolidates the engineering practices developed throughout the 30-day programme. The deliverable is a clear, testable, documented plan for completing the **Inventory Management System (IMS)**. Publishing this lesson does not mean the application has already been implemented; the capstone will be built incrementally during practical engineering work.

## Learning objectives

By the end of this lesson, you should be able to:

1. Explain the architecture and responsibilities of the capstone modules.
2. Describe the main product and inventory workflows.
3. integrate modules through defined interfaces rather than tightly coupling all code in `main.c`.
4. Define persistence and error-handling expectations.
5. Plan functional, boundary, integration, and memory-safety tests.
6. Build, run, verify, and document a C application.
7. Identify limitations and propose evidence-based improvements.

## 1. Capstone product contract

The IMS manages a collection of products. Its initial functional scope is:

- Register a product.
- Display all products and individual product details.
- Find a product by its unique ID.
- Update product information and stock quantity.
- Delete a product.
- Reject duplicate product IDs and invalid product data.
- Save records and load them on the next run.
- Report basic inventory statistics.

A product has these attributes:

| Attribute | Meaning | Initial rule |
|---|---|---|
| ID | Unique product identifier | Positive and unique |
| Name | Human-readable product name | Non-empty and bounded |
| Quantity | Units currently in stock | Zero or greater |
| Unit price | Price for one unit | Finite and non-negative |
| Category | Product classification | Non-empty or a documented default |

Keep the first version deliberately bounded. Authentication, multi-user access, networking, a graphical interface, and database integration are outside the initial capstone scope.

## 2. Architecture

The application should be separated into modules with explicit responsibilities:

```text
                 Application Interface
                       main.c
                         |
                 Inventory Service
                    inventory.c
                  /      |       \
           Product    Storage   Statistics
           Module     Module      Module
          product.c  storage.c  statistics.c
                  \      |       /
                 Shared Domain Types
                    product.h
```

- **Application interface:** displays the menu, gathers input, and reports results. It should not contain all business rules.
- **Inventory service:** coordinates add, find, update, delete, list, and sort operations.
- **Product module:** defines and validates an individual product.
- **Storage module:** loads and saves records, checks I/O failures, and rejects malformed data.
- **Statistics module:** calculates count, total quantity, low-stock count, and inventory value.
- **Input module:** centralizes line-based input and numeric conversion where useful.

The exact boundaries can evolve, but each module must have one clear reason to change.

## 3. Proposed project structure

```text
inventory-management-system/
├── README.md
├── LICENSE
├── Makefile
├── docs/
│   ├── architecture.md
│   ├── user-guide.md
│   ├── technical-documentation.md
│   ├── test-report.md
│   └── limitations.md
├── include/
│   ├── product.h
│   ├── inventory.h
│   ├── storage.h
│   ├── statistics.h
│   └── input.h
├── src/
│   ├── main.c
│   ├── product.c
│   ├── inventory.c
│   ├── storage.c
│   ├── statistics.c
│   └── input.c
├── tests/
│   ├── test_product.c
│   ├── test_inventory.c
│   ├── test_storage.c
│   └── test_integration.c
└── data/
    └── inventory.dat
```

The data file may be created at runtime; it need not be committed with sample user data.

## 4. Domain model and validation

A beginner-friendly first representation could be:

```c
#define PRODUCT_NAME_CAPACITY 50
#define PRODUCT_CATEGORY_CAPACITY 30

typedef struct {
    int id;
    char name[PRODUCT_NAME_CAPACITY];
    int quantity;
    double unit_price;
    char category[PRODUCT_CATEGORY_CAPACITY];
} Product;
```

Validation must check more than whether the first character is nonzero. For each fixed-size character array, verify that a null terminator exists within its capacity before using string functions. Also validate positive IDs, non-negative quantities, finite non-negative prices, and meaningful names/categories.

For example, the termination check can use `memchr`:

```c
#include <string.h>

if (memchr(product->name, '\\0', sizeof product->name) == NULL) {
    return false;
}
```

This prevents string operations from reading beyond the array. Include the appropriate headers and validate the pointer before accessing the structure.

**Currency design decision:** `double` is acceptable for an introductory demonstration, but binary floating-point cannot represent every decimal currency amount exactly. For a more reliable financial model, store the amount in integer minor units (for example, cents or paise) and document the chosen currency and range.

## 5. Core workflows

### Startup and loading

1. Initialize the inventory state.
2. Attempt to load the data file.
3. Distinguish a first run (file does not yet exist) from malformed data or an actual I/O failure.
4. Do not silently accept a partially corrupted file as a complete inventory.
5. Display the menu only after the startup state is known.

### Product registration

1. Read a complete input line.
2. Convert and validate each field.
3. Check the product ID for duplicates.
4. Check available capacity or allocate storage safely.
5. Add the product only after all validation succeeds.
6. Report a specific success or failure result.

### Update and deletion

Find a product by ID first. Update only the requested fields and revalidate the resulting product. For deletion, confirm the record exists, remove it safely, and preserve the remaining records.

### Saving and shutdown

Save changes at a defined point, check write and close errors, then release owned memory and other resources. If saving fails, report the failure clearly; do not claim that the data was saved.

## 6. Build and run

A simple starting Makefile for GCC is:

```make
CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g
TARGET = inventory
SOURCES = src/main.c src/product.c src/inventory.c src/storage.c src/statistics.c src/input.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -Iinclude $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe
```

Run `make` to build and `make clean` to remove the executable. This is a starter build file: later improvements can add separate object files, generated header dependencies, and test targets. On Windows, use a shell that provides Make (such as the MSYS2 environment) or adapt the commands to the installed toolchain.

## 7. Verification strategy

Test the application at multiple levels:

- **Unit tests:** product validation, calculations, search, and individual inventory operations.
- **Boundary tests:** zero quantity, maximum supported capacity, empty names, long input, and numeric limits.
- **Invalid-input tests:** malformed numbers, negative values, duplicate IDs, and invalid menu choices.
- **Integration tests:** add a product, save, restart, load, find, update, and delete.
- **Persistence tests:** missing file, malformed record, incomplete read, and write failure.
- **Memory-safety tests:** allocation failure paths, leaks, invalid accesses, and ownership cleanup.
- **Regression tests:** rerun previously passing tests after changes.

Use compiler warnings and, where supported, AddressSanitizer and UndefinedBehaviorSanitizer. Do not treat a successful compilation as proof that the program is correct.

## 8. Demonstration scenario

Prepare a repeatable demonstration:

1. Start with an empty or known test data file.
2. Register three products with different quantities and categories.
3. Display the inventory.
4. Search for one product by ID.
5. Update its quantity.
6. Sort the list using one supported ordering.
7. Display the inventory statistics.
8. Save and exit.
9. Restart the application and verify that the changes persisted.
10. Demonstrate at least one invalid input and explain the response.

The demonstration should show observable behaviour, not merely describe intended features.

## 9. Documentation deliverables

The final project should include:

- **README:** purpose, features, prerequisites, build/run instructions, and example workflow.
- **Architecture document:** modules, responsibilities, interfaces, and data flow.
- **User guide:** menu operations and input expectations.
- **Technical documentation:** data model, persistence format, ownership rules, and error handling.
- **Test report:** test environment, cases, results, and known failures.
- **Limitations:** what is not implemented, known constraints, and reasonable next steps.

Never claim a feature is implemented or tested unless you have evidence from the actual project.

## 10. Independent engineering exercises

Complete the exercises in [exercises/README.md](exercises/README.md). Use the project specification and supporting documents in the `project/` directory as the capstone reference.

## 11. Completion criteria

The 30-day curriculum's material is now published, but the programme is not fully completed until the practical capstone is built and assessed. The final assessment must be based on working behaviour, source quality, tests, and documentation—not on the existence of lesson files.

See:
- [Capstone project specification](project/README.md)
- [Architecture guide](project/architecture.md)
- [Documentation checklist](project/documentation-checklist.md)
- [Final assessment](project/final-assessment.md)

## Final engineering principle

The objective is not to assemble every example from the previous 29 days into one large file. It is to apply the concepts deliberately: define interfaces, separate responsibilities, manage ownership, validate input, test failure paths, and document decisions. Build the IMS incrementally and understand each module before integrating it.

---

## Lesson navigation

[← Day 29](../day-29/README.md) · [Programme roadmap](../curriculum/30-day-roadmap.md)
