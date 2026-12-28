# Day 22 Project — Build the Modular Inventory System

## Objective

Create a repeatable build workflow for the existing multi-file Inventory Management System using GCC and Make.

This project focuses on compilation, linking, and build automation. It does not require redesigning the inventory application's features.

## Target structure

```text
inventory-system/
├── include/
│   ├── product.h
│   ├── inventory.h
│   └── storage.h
├── src/
│   ├── main.c
│   ├── product.c
│   ├── inventory.c
│   └── storage.c
├── build/
├── data/
├── Makefile
└── README.md
```

Adapt the module names to the actual source files in the current capstone.

## Requirements

1. Keep public declarations in header files.
2. Compile each implementation file separately into an object file.
3. Link the object files into one executable.
4. Use C17 and consistent warning flags.
5. Use Make to automate compilation and linking.
6. Store generated object files in a build directory.
7. Add a clean target.
8. Ensure the build can be repeated from a clean state.
9. Verify that changing one implementation file rebuilds the relevant object and relinks the executable.

## Suggested build flags

```makefile
CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -g
CPPFLAGS = -Iinclude
```

## Engineering tasks

### Task 1 — Inventory the source tree

List all source and header files. Identify which source file contains `main` and which modules depend on which headers.

### Task 2 — Compile independently

Compile each source file into an object file. Resolve compiler warnings and errors before linking.

### Task 3 — Link the application

Link all required object files into one executable. Investigate any unresolved or duplicate symbols.

### Task 4 — Automate the build

Write a Makefile with a default build target, object-file rules, and a clean target.

### Task 5 — Verify incremental builds

Change one source file and run Make again. Record which targets are rebuilt and why.

### Task 6 — Document the workflow

Record the compiler version, build command, output executable, and clean command in the project README.

## Acceptance criteria

- [ ] All required source files compile.
- [ ] The application links successfully.
- [ ] The executable starts and runs the existing application.
- [ ] Compiler warnings are reviewed.
- [ ] Make builds the project from a clean state.
- [ ] Generated object files are kept separate from source files.
- [ ] The clean target removes generated outputs.
- [ ] Incremental build behaviour is demonstrated.

## Deliverables

1. Makefile.
2. Updated project organization, if required.
3. A successful build log.
4. A short note explaining module dependencies and the build process.

**Completion note:** Publishing this project brief does not mean the capstone build has been completed.
