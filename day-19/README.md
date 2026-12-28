# Day 19 — Header Files, Source Files, and the C Preprocessor

**Phase:** IV — Software Engineering  
**Standard:** C17  
**Estimated time:** 3–4 hours  
**Capstone connection:** Transform the inventory application from a collection of examples into a modular C program.

## Learning objectives

By the end of this lesson, you should be able to:

1. Explain why a larger C program is divided into multiple files.
2. Distinguish declarations from definitions.
3. Explain the roles of `.c` and `.h` files.
4. Create and use header guards.
5. Explain what the preprocessor does.
6. Use basic macros and conditional compilation.
7. Compile and link multiple C source files.
8. Keep a module's public interface separate from its private implementation.

## 1. Why split a program into files?

A small demonstration can fit in one source file. An inventory application has several responsibilities: product registration, stock updates, searching, calculations, and eventually file storage. Keeping every function in one file makes the program harder to navigate, test, and maintain.

A modular design groups related functionality. For example:

```text
inventory_app/
├── main.c
├── product.c
├── product.h
├── inventory.c
├── inventory.h
├── search.c
└── search.h
```

Each module has a defined responsibility. The product module can own product-related data and operations; the inventory module can coordinate stock operations.

## 2. Declaration versus definition

A **declaration** tells the compiler that an identifier exists and describes its type or function signature. A **definition** provides the actual implementation (or, for an object, its storage definition).

Declaration:

```c
int add(int a, int b);
```

Definition:

```c
int add(int a, int b)
{
    return a + b;
}
```

The semicolon in the declaration is important. A function declaration is often called a *prototype*.

## 3. The role of header and source files

- A `.h` header generally contains the public declarations a client module needs: function prototypes, shared structure definitions, type declarations, and carefully chosen macros.
- A `.c` source file contains function definitions and implementation details.

A header does not normally get compiled as an independent source file. Instead, `#include` causes its contents to be processed as part of the including source file.

### Header: `math_utils.h`

```c
#ifndef MATH_UTILS_H
#define MATH_UTILS_H

int add(int a, int b);
int subtract(int a, int b);

#endif
```

### Implementation: `math_utils.c`

```c
#include "math_utils.h"

int add(int a, int b)
{
    return a + b;
}

int subtract(int a, int b)
{
    return a - b;
}
```

### Client: `main.c`

```c
#include <stdio.h>
#include "math_utils.h"

int main(void)
{
    printf("Sum: %d\\n", add(12, 5));
    printf("Difference: %d\\n", subtract(12, 5));
    return 0;
}
```

The client includes the header so the compiler knows the function declarations when it checks the calls. The implementations are supplied by `math_utils.c` during the build.

### Quoted and angle-bracket includes

- `#include "math_utils.h"` is commonly used for project headers. The implementation typically searches the directory containing the including file first, followed by configured include paths.
- `#include <stdio.h>` is commonly used for standard or implementation-provided headers. The search locations are determined by the compiler implementation and its configuration.

These are conventional search rules; the exact search paths depend on the toolchain.

## 4. Header guards

A header can be included more than once, directly or through other headers. Reprocessing the same declarations can cause redefinition errors. A header guard prevents the contents from being processed more than once within a single translation unit.

```c
#ifndef PRODUCT_H
#define PRODUCT_H

struct Product {
    int id;
    char name[50];
    int quantity;
};

void display_product(const struct Product *product);
int update_quantity(struct Product *product, int quantity);

#endif
```

The preprocessor checks whether `PRODUCT_H` is defined. If not, it defines the macro and processes the header contents. Later inclusions in that same translation unit skip the guarded contents.

Use a distinct guard name for each header.

## 5. The C preprocessor

The preprocessor handles directives beginning with `#` before the compiler proper processes the resulting translation unit.

Common directives include:

| Directive | Purpose |
|---|---|
| `#include` | Includes the contents of another file |
| `#define` | Defines a macro |
| `#ifdef` / `#ifndef` | Tests whether a macro is defined |
| `#if` / `#else` / `#endif` | Selects code based on a preprocessing condition |

A macro performs preprocessor substitution. It is not a typed C variable and does not receive normal type checking. Prefer a `const` object or an enum for ordinary typed constants when appropriate. Macros remain useful for include guards and conditional compilation.

Example macro:

```c
#define MAX_PRODUCTS 100
```

A conditional compilation example is provided in `examples/preprocessor/conditional_compilation.c`.

## 6. Translation units, compilation, and linking

Each `.c` file is normally compiled as a separate **translation unit** after preprocessing. The compiler produces object code for each translation unit. The **linker** then combines object files and required libraries into an executable, resolving references between them.

Build the basic example from its directory:

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c math_utils.c -o calculator
```

Run it:

```bash
./calculator
```

On Windows, run `calculator.exe`.

You can also compile and link in separate stages:

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -c main.c
gcc -std=c17 -Wall -Wextra -Wpedantic -c math_utils.c
gcc main.o math_utils.o -o calculator
```

The `-c` option compiles a source file without linking it into an executable.

## 7. Guided lab — build a product module

Open `examples/product_module/` and examine these three files:

- `product.h`: the public interface and shared structure definition.
- `product.c`: the implementation.
- `main.c`: a client that uses the product module.

Build from that directory:

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c product.c -o product_demo
```

Run `./product_demo` (or `product_demo.exe` on Windows).

### Private helper functions

A function defined at file scope with the `static` storage-class specifier has **internal linkage**: it is visible only within that translation unit. This is useful for implementation helpers that should not be part of a module's public interface. The product example uses a private validation helper.

Do not include a `.c` file from another `.c` file. Include the header and compile the required source files as part of the build.

## 8. Common errors and how to diagnose them

| Symptom | Likely cause |
|---|---|
| Compiler reports an unknown function or incompatible call | Missing declaration or mismatched prototype |
| Linker reports an undefined reference | The source file containing the definition was not linked, or the symbol name/signature does not match |
| Linker reports multiple definitions | A non-`static` function or object was defined in multiple translation units, often because an implementation was placed in a header |
| Structure or type is redefined | Missing or incorrect header guard, or duplicate definitions |
| A private helper cannot be called from another file | It has internal linkage because it is declared/defined `static` |
| A header file is compiled as if it were a source file | Build the relevant `.c` files; include headers from them |

## 9. Independent exercises

Complete the exercises in `exercises/README.md`. They move from explaining file roles to creating and building a small multi-file product module.

## 10. Capstone connection

The inventory capstone will use modules to separate responsibilities. This day establishes the interface/implementation boundary. Later days will add persistence, defensive error handling, build automation, and testing. Do not introduce a Makefile yet; Make is covered on Day 22.

## 11. Assessment checklist

You should be able to:

- [ ] Explain the difference between a declaration and a definition.
- [ ] Explain what belongs in a header and what belongs in a source file.
- [ ] Add a working header guard.
- [ ] Explain the purpose of preprocessing.
- [ ] Describe a translation unit, object file, and linker.
- [ ] Compile and link a program containing multiple `.c` files.
- [ ] Explain why a file-scope `static` helper is private to its translation unit.
- [ ] Build and run the product module example with warnings enabled.

**Day 19 is complete only after the practical implementation and assessment have been reviewed. Publishing this lesson does not mark those activities complete.**

---

## Lesson navigation

[← Day 18](../day-18/README.md) · [Day 20 →](../day-20/README.md)
