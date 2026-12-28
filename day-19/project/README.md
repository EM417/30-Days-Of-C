# Day 19 Project — Modular Product Management Component

## Goal

Create a small product-management component whose public interface is separated from its implementation.

## Required structure

```text
product_module/
├── main.c
├── product.c
└── product.h
```

## Requirements

1. Define a `struct Product` containing an ID, a name, and a quantity.
2. Declare the public product operations in `product.h`.
3. Add a unique header guard.
4. Implement the public operations in `product.c`.
5. Use at least one file-scope `static` helper for an implementation detail.
6. Include `product.h` from both `product.c` and `main.c`.
7. Do not include a `.c` file from another source file.
8. Validate pointers and reject invalid quantities before modifying data.
9. Compile and link the program with C17 and warnings enabled.

## Suggested public interface

```c
void display_product(const struct Product *product);
int update_quantity(struct Product *product, int quantity);
```

You may add functions if you can explain why they belong in the public interface.

## Build command

From the project directory:

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c product.c -o product_app
```

Run `./product_app` on Linux/macOS or `product_app.exe` on Windows.

## Deliverables

- `product.h`
- `product.c`
- `main.c`
- A short explanation of the public interface and private implementation helper.
- The build command and evidence that the program runs.
- A short reflection on one compiler or linker problem you encountered, or why you encountered none.

## Review criteria

- Correct declaration/definition separation.
- Header guard works.
- Public interface is small and understandable.
- Private helper has internal linkage.
- Pointer and input validation are appropriate.
- Program compiles and links without warnings.
