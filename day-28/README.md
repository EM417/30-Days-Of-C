# Day 28 — C Standard Library and Advanced Interfaces

## Learning objectives

By the end of this lesson, you should be able to:

- Identify the responsibilities of important C standard-library headers.
- Use string, memory, character, and numeric utilities safely.
- Sort and search arrays using `qsort()` and `bsearch()`.
- Declare and use function pointers.
- Pass callbacks to reusable functions.
- Understand variadic functions and their contracts.
- Design a reusable inventory utility module.

## 1. The C standard library

The C standard library provides functions, types, and macros for common programming tasks. It helps avoid unnecessary reinvention and provides familiar interfaces.

| Header | Main responsibility |
|---|---|
| `stdio.h` | Input/output and file operations |
| `stdlib.h` | Allocation, conversions, sorting, utilities |
| `string.h` | String and memory operations |
| `ctype.h` | Character classification and conversion |
| `math.h` | Mathematical functions |
| `time.h` | Calendar time |
| `stdbool.h` | Boolean type and values |
| `stdint.h` | Fixed-width integer types |
| `stddef.h` | Common types such as `size_t` |
| `limits.h` | Integer limits |
| `float.h` | Floating-point limits |
| `errno.h` | Error reporting through `errno` |
| `assert.h` | Assertions |
| `stdarg.h` | Variable-length argument lists |
| `inttypes.h` | Formatting and conversion macros for fixed-width integers |

## 2. String and memory utilities

The `string.h` header includes:

- `strlen()`: calculate string length.
- `strcpy()`: copy a string.
- `strncpy()`: copy up to a specified number of characters; it does not guarantee null termination in every case.
- `strcat()`: append a string.
- `strcmp()`: compare strings.
- `strchr()`: locate a character.
- `strstr()`: locate a substring.
- `strcspn()`: calculate the initial segment length excluding specified characters.

Functions such as `strcpy()` and `strcat()` do not know the destination capacity. The caller must ensure enough space.

Memory functions include:

- `memcpy()`: copy non-overlapping memory regions.
- `memmove()`: copy memory regions that may overlap.
- `memset()`: fill a memory region with a byte value.
- `memcmp()`: compare memory regions.

Use `memcpy()` only when the source and destination regions do not overlap. See [string_utilities.c](examples/string_utilities.c) and [memory_utilities.c](examples/memory_utilities.c).

## 3. Character classification and conversion

The `ctype.h` header provides:

| Function | Purpose |
|---|---|
| `isalpha()` | Is the character a letter? |
| `isdigit()` | Is it a decimal digit? |
| `isalnum()` | Is it a letter or digit? |
| `isspace()` | Is it whitespace? |
| `islower()` | Is it lowercase? |
| `isupper()` | Is it uppercase? |
| `tolower()` | Convert to lowercase |
| `toupper()` | Convert to uppercase |

When passing a plain `char`, convert it to `unsigned char` before using these functions, unless its value is already known to be in the valid range. See [character_utilities.c](examples/character_utilities.c).

## 4. Numeric conversion and utility functions

Important `stdlib.h` facilities include:

- `strtol()`, `strtoul()`, and `strtod()` for converting strings to numbers.
- `qsort()` for sorting arrays.
- `bsearch()` for searching sorted arrays.
- `abs()` for the absolute value of an integer.
- `malloc()`, `calloc()`, `realloc()`, and `free()` for dynamic memory management.

Prefer `strtol()` and related conversion functions over `atoi()` when input validation matters. They allow the caller to inspect where conversion stopped and whether a range error occurred.

### 4.1 Sorting with qsort

`qsort()` accepts an array, its element count, element size, and a comparison function.

A comparison function returns a negative value, zero, or a positive value according to the ordering of its two elements. Avoid returning the result of subtraction for arbitrary integers because that subtraction can overflow.

See [qsort_demo.c](examples/qsort_demo.c).

### 4.2 Searching with bsearch

`bsearch()` performs a binary search. The array must already be sorted according to the same comparison ordering used by the search.

See [bsearch_demo.c](examples/bsearch_demo.c).

## 5. Function pointers

A function pointer stores the address of a function with a compatible function type.

Example:

```c
void greet(void)
{
    puts("Welcome");
}

int main(void)
{
    void (*function_pointer)(void) = greet;
    function_pointer();
}
```

The declaration `void (*function_pointer)(void)` means:

- The pointed-to function returns `void`.
- The pointer is named `function_pointer`.
- The function accepts no parameters.

Function pointer types must match the function's return and parameter types.

See [function_pointer.c](examples/function_pointer.c).

## 6. Callbacks

A callback is a function passed to another function so that it can be invoked during that function's execution.

Callbacks separate the mechanism of processing from the behaviour applied to each item. For example, one product traversal function can display products, inspect low stock, or calculate another property by receiving a different callback.

See [callbacks.c](examples/callbacks.c).

## 7. Variadic functions

A variadic function accepts a variable number of arguments. The `printf()` family is a familiar example.

Use `stdarg.h` to implement one:

| Macro/type | Purpose |
|---|---|
| `va_list` | Argument traversal state |
| `va_start()` | Start accessing variable arguments |
| `va_arg()` | Retrieve the next argument |
| `va_end()` | Finish argument processing |
| `va_copy()` | Copy a `va_list` state |

C does not automatically validate the number or types of variadic arguments. The function must have a contract, such as a count argument or a sentinel, and callers must obey it. Retrieving an argument with the wrong type or reading beyond the supplied arguments causes undefined behaviour.

The example uses a count and adds that many `int` arguments. See [variadic_function.c](examples/variadic_function.c).

## 8. Designing flexible interfaces

Consider a product processor that accepts a callback:

```c
typedef void (*ProductHandler)(const struct Product *);

void process_products(
    const struct Product products[],
    size_t count,
    ProductHandler handler
);
```

The processing function controls traversal. The callback controls what happens to each product. This allows the same traversal logic to be reused without changing its implementation.

See [inventory_processing.c](examples/inventory_processing.c).

## 9. Practical lab — Inventory Utility Toolkit

Build a reusable utility module for the Inventory Management System.

### Functional requirements

1. Validate and normalise product names.
2. Validate product codes using character classification.
3. Sort products by ID, name, or quantity.
4. Search for a product in an appropriately sorted array.
5. Apply a callback to every product.
6. Calculate totals using a variadic function.
7. Return clear status values when operations fail.

### Engineering requirements

- Use appropriate standard-library headers.
- Separate declarations and implementations.
- Validate pointers and array sizes.
- Avoid buffer overflows and invalid memory operations.
- Document public function contracts.
- Use function pointers only where they provide a real benefit.

The project directory contains a starter module and a working example. Extend it rather than treating it as a finished production library.

## 10. Independent exercises

Complete the exercises in [exercises/README.md](exercises/README.md). Include test cases and explain the behaviour you observe.

## 11. Capstone connection

The inventory application can reuse string validation, sorting, searching, and callback-based processing. These facilities reduce duplicated code and make the application easier to extend.

## 12. Assessment checklist

- [ ] I can identify the responsibilities of major standard-library headers.
- [ ] I can use string and memory utilities safely.
- [ ] I can classify and convert characters.
- [ ] I can use `qsort()` and `bsearch()` correctly.
- [ ] I understand function-pointer declarations.
- [ ] I can implement and use callbacks.
- [ ] I understand variadic function contracts and limitations.
- [ ] I can design a reusable module with a header and implementation file.
- [ ] I can integrate these facilities into the inventory application.

## Build guidance

Compile a single-file example with GCC:

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow examples/function_pointer.c -o function_pointer
```

Compile the project module:

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow project/main.c project/inventory_utils.c -o inventory_toolkit
```

## Deliverables

- Ten focused examples.
- Completed independent exercises.
- Inventory Utility Toolkit project implementation.
- A short test report covering normal and invalid inputs.

---

## Lesson navigation

[← Day 27](../day-27/README.md) · [Day 29 →](../day-29/README.md)
