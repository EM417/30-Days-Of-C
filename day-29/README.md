# Day 29 — Integration, Testing, and Memory Safety

## Learning objectives

By the end of this lesson, you should be able to:

1. Explain software integration and why integration defects occur.
2. Distinguish unit, integration, system, and regression testing.
3. Design test cases for normal, boundary, and invalid inputs.
4. Test functions and modules independently.
5. Understand memory-safety defects in C.
6. Use AddressSanitizer and UndefinedBehaviorSanitizer where supported.
7. Test dynamic memory allocation and cleanup.
8. Verify file persistence and recovery behaviour.
9. Build a repeatable test process for a modular C application.
10. Integrate the Inventory Management System into a testable application.

## 1. Understanding software integration

Throughout this programme, we have created components for product registration, searching, sorting, dynamic memory management, linked lists, hash tables, file persistence, error handling, and utility functions.

Individually, these components may work correctly. That does not guarantee that the complete application will work correctly.

**Integration** is the process of connecting independently developed components and ensuring that they operate correctly together.

For example, the product module may store IDs as integers, the search module may expect the same representation, and the storage module may accidentally read IDs using an incompatible format. Each module might compile independently, but the complete application can still produce incorrect results.

Integration testing helps identify defects in the interaction between components.

## 2. Types of software testing

| Testing level | What it verifies | Example |
|---|---|---|
| Unit testing | Individual functions or small units | Test product validation |
| Integration testing | Connected modules | Test product creation and saving |
| System testing | Complete application | Register, search, update, and save |
| Regression testing | Previously working functionality after changes | Ensure a new search feature does not break registration |

### 2.1 Unit testing

A unit is a small, independently testable part of a program, usually a function.

Consider:

```c
int is_valid_quantity(int quantity)
{
    return quantity >= 0 && quantity <= 10000;
}
```

Test positive values, zero, the upper limit, negative values, and values above the limit. A function that works for one example is not necessarily correct.

### 2.2 Integration testing

An integration test might:

1. Create a product.
2. Add it to the inventory.
3. Save it to a file.
4. Load it again.
5. Verify that its information is unchanged.

This tests the interaction between modules.

### 2.3 System testing

Test the complete application from the user's perspective:

1. Start the application.
2. Register products.
3. Display inventory.
4. Search for a product.
5. Update its quantity.
6. Delete a product.
7. Save the inventory.
8. Restart the application.
9. Verify the stored records.

### 2.4 Regression testing

Every new feature can break existing functionality. Regression tests allow us to rerun previous tests after changes. Adding sorting, for example, should not break product registration or file persistence.

## 3. Designing test cases

Testing requires deliberate test cases rather than random inputs.

Suppose a function accepts product quantities between 0 and 10,000.

| Test case | Input | Expected result |
|---|---:|---|
| Normal | 150 | Accept |
| Minimum | 0 | Accept |
| Maximum | 10000 | Accept |
| Negative | -5 | Reject |
| Above maximum | 10001 | Reject |
| Invalid text | `"hello"` | Reject before conversion |

Three important categories:

- **Normal cases:** Inputs the application is expected to receive.
- **Boundary cases:** Inputs at or near the limits.
- **Invalid cases:** Inputs that violate the function's contract.

### Practical example

See [test_product_validation.c](examples/test_product_validation.c). It tests a small validation function against several expected outcomes and reports failures.

## 4. Assertions and test results

An assertion checks whether a condition that should be true is actually true.

The standard `assert.h` macro is useful for checking internal invariants during development:

```c
#include <assert.h>

assert(product_count <= product_capacity);
```

Assertions are not a substitute for validating user input. They can be disabled when `NDEBUG` is defined, so never rely on them to handle untrusted input or required runtime error handling.

A test should report what was expected and what actually happened. See [test_assertions.c](examples/test_assertions.c).

## 5. Memory safety in C

C gives programmers significant control over memory. That control also means that mistakes can cause serious defects.

### 5.1 Buffer overflow

A buffer is a fixed-size memory region. Writing beyond its capacity can corrupt other memory.

```c
char name[5];
strcpy(name, "Alexander"); /* Defective: destination is too small. */
```

The destination must have sufficient capacity for the complete string, including its null terminator.

### 5.2 Use-after-free

A program must not access dynamically allocated memory after releasing it.

```c
int *number = malloc(sizeof *number);
if (number == NULL) {
    return 1;
}
*number = 100;
free(number);
/* Accessing *number here would be invalid. */
number = NULL;
```

### 5.3 Memory leak

A memory leak occurs when allocated memory is no longer reachable for release. Every successful allocation needs a clear ownership and cleanup plan.

### 5.4 Double free

Releasing the same allocation more than once is undefined behaviour. Setting a pointer to `NULL` after freeing it can prevent repeated cleanup through that particular pointer, but it does not solve ownership problems involving other aliases.

### 5.5 Out-of-bounds access

Reading or writing outside an array's valid elements is undefined behaviour. Check indices and lengths before accessing an array.

See [test_memory_safety.c](examples/test_memory_safety.c) for a safe allocation and cleanup example. Defective examples should be isolated and run only when deliberately investigating a sanitizer report.

## 6. Using sanitizers

Sanitizers are compiler-supported runtime tools that help detect certain programming errors.

- **AddressSanitizer (ASan):** Detects many memory errors, including out-of-bounds accesses and use-after-free.
- **UndefinedBehaviorSanitizer (UBSan):** Detects many operations that have undefined behaviour.

With a GCC build that supports these sanitizers:

```sh
gcc -std=c17 -Wall -Wextra -g \
    -fsanitize=address,undefined \
    -fno-omit-frame-pointer main.c -o program
```

Then run the program:

```sh
./program
```

On Windows, sanitizer availability depends on the compiler distribution and runtime. Verify support in the actual environment rather than assuming every MinGW build supports both.

Sanitizers do not prove a program is defect-free. They detect certain defects when the relevant code paths execute.

## 7. Testing dynamic memory allocation

Dynamic allocation can fail. A robust application must handle that possibility.

```c
int *numbers = malloc(count * sizeof *numbers);

if (numbers == NULL) {
    fprintf(stderr, "Memory allocation failed.\\n");
    return 1;
}
```

Before calculating allocation sizes, check that multiplication cannot overflow. For an array of `count` elements of type `T`, a typical guard is:

```c
if (count > SIZE_MAX / sizeof *numbers) {
    /* Requested size cannot be represented. */
    return 1;
}
```

Include `stdint.h` for `SIZE_MAX` where provided by the implementation. Release every successful allocation on all relevant exit paths.

See [test_memory_safety.c](examples/test_memory_safety.c).

## 8. Testing file persistence

The Inventory Management System must retain information between executions. Test more than whether a file can be opened.

| Scenario | Expected behaviour |
|---|---|
| File exists and is valid | Load records |
| File does not exist | Handle first-run state |
| File is empty | Handle empty inventory |
| File is malformed | Report an error |
| File is incomplete | Reject or recover according to the documented format |
| File cannot be written | Report failure |
| File contains many records | Respect capacity and memory limits |

A successful call to `fopen()` does not mean the complete file is valid. Check read results, write results, and closing errors where relevant.

See [test_file_persistence.c](examples/test_file_persistence.c).

## 9. Practical lab — Inventory System Integration Test Suite

Build tests for the Inventory Management System as a complete application.

### Proposed project structure

```text
day-29/
├── README.md
├── examples/
│   ├── test_assertions.c
│   ├── test_product_validation.c
│   ├── test_boundary_values.c
│   ├── test_memory_safety.c
│   ├── test_file_persistence.c
│   └── test_runner.c
├── exercises/
│   └── README.md
└── project/
    ├── README.md
    ├── tests/
    │   ├── test_product.c
    │   ├── test_inventory.c
    │   ├── test_storage.c
    │   └── test_integration.c
    └── test_plan.md
```

### Implementation requirements

The test suite should verify:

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

### Engineering expectations

- Separate test logic from application logic.
- Make test results reproducible.
- Test successful and unsuccessful operations.
- Use assertions for internal invariants.
- Use runtime validation for untrusted input.
- Run memory-safety tools where supported.
- Document defects and their resolutions.

## 10. Independent exercises

Complete the exercises in [exercises/README.md](exercises/README.md). Include source code, expected results, actual results, and explanations.

## 11. Capstone integration

Day 29 prepares the Inventory Management System for final completion. We now evaluate the behaviour of the complete application rather than only isolated demonstrations.

The final system should have modular source code, consistent data structures, reliable input validation, defined memory ownership, persistent records, search and sorting, error handling, a repeatable test suite, and documented limitations.

## 12. Assessment checklist

- [ ] I understand the four testing levels.
- [ ] I can design normal, boundary, and invalid test cases.
- [ ] I can write tests for individual functions.
- [ ] I understand common memory-safety defects.
- [ ] I can use compiler warnings.
- [ ] I understand the purpose and limitations of ASan and UBSan.
- [ ] I can test file persistence.
- [ ] I can test connected application modules.
- [ ] I can run regression tests.
- [ ] I can document and explain test results.

## Build guidance

Compile a single-file example with GCC:

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow \
    examples/test_product_validation.c -o test_product_validation
```

Run it:

```sh
./test_product_validation
```

The project specification is an integration-test design exercise. Its tests will be connected to the actual capstone modules during implementation.

## Deliverables

- Six focused examples.
- Completed independent exercises.
- Inventory System Integration Test Suite.
- A test plan and test report.
- Evidence of sanitizer runs where supported.

---

## Lesson navigation

[← Day 28](../day-28/README.md) · [Day 30 →](../day-30/README.md)
