# Day 20 Project — Persistent Inventory Storage

## Goal

Add a file-storage module to the inventory application so that product records survive between executions.

## Required structure

    inventory_app/
    ├── main.c
    ├── product.h
    ├── product.c
    ├── storage.h
    └── storage.c

## Functional requirements

1. Load product records when the application starts.
2. Save product records to a persistent file.
3. Preserve records when adding new products.
4. Handle a missing or inaccessible file.
5. Detect malformed records and invalid product values.
6. Prevent writes beyond the available array capacity.
7. Check write, read, and close failures where appropriate.
8. Keep storage logic separate from product operations.

## Suggested interface

    int save_products(const char *filename,
                      const struct Product products[],
                      int count);

    int load_products(const char *filename,
                      struct Product products[],
                      int capacity);

## Initial record format

Use one record per line:

    101 15 Laptop
    102 30 Keyboard

This introductory format stores an ID, quantity, and one-word name. Document its limitations. Do not assume that whitespace-containing names or arbitrary text are supported.

## Build command

From the persistent_inventory directory:

    gcc -std=c17 -Wall -Wextra -Wpedantic main.c product.c storage.c -o inventory

On Windows, run inventory.exe; on Linux/macOS, run ./inventory.

Before running the example, create a valid products.txt file in the program's working directory, for example:

    101 15 Laptop
    102 30 Keyboard
    103 45 Mouse

The sample program loads these records, adds a Monitor if capacity allows, and saves the resulting inventory.

## Deliverables

- product.h and product.c.
- storage.h and storage.c.
- main.c.
- A sample data file.
- Build command and successful run evidence.
- Evidence that records survive program termination.
- A short explanation of the record format and its limitations.

## Review criteria

- Correct use of file modes and stream operations.
- File-opening, reading, writing, and closing errors are handled.
- Malformed records are rejected.
- Capacity is enforced.
- Product and storage responsibilities are separated.
- The persistence round trip works across separate program executions.
