# Day 21 — Error Handling and Defensive Programming

**Phase:** IV — Software Engineering  
**Standard:** C17  
**Estimated time:** 3–4 hours  
**Capstone:** Inventory Management System

## Learning objectives

By the end of this lesson, you should be able to:

1. Distinguish compile-time, link-time, runtime, and logical errors.
2. Validate user input rather than assuming it is correct.
3. Use return values and status codes to report success or failure.
4. Understand the role and limitations of `errno` and `perror`.
5. Check pointers, ranges, capacities, and arithmetic before using them.
6. Detect integer-conversion and arithmetic overflow.
7. handle allocation failures and use `realloc` safely.
8. Design cleanup paths that release resources consistently.

## 1. What is error handling?

An error is a condition that prevents an operation from producing its intended result. Error handling is the deliberate process of detecting that condition, communicating it, and deciding how the program should continue or stop.

Four useful categories:

| Category | Meaning | Example |
|---|---|---|
| Compile-time | The compiler cannot translate the source | Missing semicolon or invalid type |
| Link-time | Required compiled definitions cannot be connected | Calling a function whose definition is missing |
| Runtime | A problem occurs while the program executes | File cannot be opened |
| Logical | The program runs but produces an incorrect result | Adding stock when the user requested a subtraction |

Compiler diagnostics, debugger output, and runtime error messages are different tools. A program should also detect expected failures itself.

## 2. Validate input

Never assume input is valid merely because the user was asked for a number.

A basic `scanf` call can report whether conversion succeeded:

```c
int quantity;

if (scanf("%d", &quantity) != 1) {
    printf("Invalid quantity.\\n");
    return 1;
}

if (quantity < 0) {
    printf("Quantity cannot be negative.\\n");
    return 1;
}
```

This is useful for introducing input validation, but `scanf` can leave unwanted characters in the input stream. For more controlled input, read a complete line with `fgets` and parse it using `strtol`.

See `examples/input_validation.c` and `examples/strtol_validation.c`.

## 3. Parse integers with strtol

`strtol` converts text into a `long`. It provides information that lets the program detect invalid input and range errors.

Important elements:

- Set `errno = 0` before conversion.
- Pass an end-pointer so you can determine where conversion stopped.
- Reject input when no digits were converted.
- Reject `ERANGE`.
- Check that the result fits the destination type.
- Reject unexpected characters after the number.

The dedicated example also detects an overlong input line instead of silently parsing only its first part.

## 4. Return values and status codes

A function should communicate whether it succeeded. One common C pattern is to return a status code and place the actual result in an output parameter.

```c
int calculate_new_quantity(int current, int requested, int *result)
{
    if (result == NULL || current < 0 || requested < 0) {
        return 0;
    }

    if (requested > INT_MAX - current) {
        return 0;
    }

    *result = current + requested;
    return 1;
}
```

Here, `1` means success and `0` means failure. The result is written only after validation succeeds. The caller must check the status before using the output value.

See `examples/status_codes.c`.

## 5. errno and perror

Some standard-library functions use `errno` to provide additional information about a failure. For example, a file-opening operation may fail because the file does not exist or permission is denied.

`perror("fopen")` prints the supplied context followed by a message corresponding to the current `errno`.

Important limitations:

- Not every function uses `errno`.
- A return value must still be checked.
- Read `errno` only when the function's documented contract says it is meaningful after failure.
- Do not assume `errno` is reset to zero after success.

See `examples/errno_perror.c`.

## 6. Defensive programming

Defensive programming means checking assumptions at the boundary of an operation instead of trusting that every caller has behaved correctly.

Examples of assumptions to verify:

- A pointer is not `NULL`.
- A string is terminated within its available buffer.
- An array index is within bounds.
- A requested quantity is valid.
- A capacity is positive and within an application limit.
- A calculation will not overflow.
- A file or allocation operation succeeded.

Defensive checks do not replace a clear function contract. A function should document what inputs it accepts and what its return value means.

See `examples/pointer_validation.c`.

## 7. Integer overflow and boundaries

Signed integer overflow in C is undefined behaviour. Do not perform an addition and then check whether the result became too large: the overflow may already have occurred.

For nonnegative values, check before adding:

```c
if (requested > INT_MAX - current) {
    /* Addition would exceed INT_MAX. */
    return 0;
}
```

Use `INT_MAX` and `INT_MIN` from `<limits.h>`. Do not assume that `int` is exactly 32 bits.

See `examples/integer_overflow.c`.

## 8. Allocation failures and realloc

Dynamic memory allocation can fail. Always check the returned pointer before using it.

A common mistake is overwriting the only pointer with the result of `realloc`:

```c
items = realloc(items, new_capacity * sizeof *items);
```

If allocation fails, `realloc` returns `NULL` and the original allocation remains allocated. The assignment above loses the only pointer to that allocation.

Use a temporary pointer:

```c
struct Product *temporary =
    realloc(items, new_capacity * sizeof *items);

if (temporary == NULL) {
    /* items still points to the original allocation. */
    return 0;
}

items = temporary;
```

Also check multiplication before calculating allocation sizes, because `new_capacity * sizeof *items` can overflow `size_t`.

See `examples/allocation_failure.c` and `examples/realloc_safety.c`.

## 9. Resource cleanup

Resources include allocated memory and open files. Every successful acquisition should have a clearly defined release path.

For a function that opens a file and allocates memory, consider what must be released if the second operation fails. A single cleanup section can make this easier to reason about.

See `examples/cleanup_paths.c`.

## 10. Guided lab — defensive inventory operations

Build a small module that safely increases a product's stock quantity.

Requirements:

1. Reject a null product pointer.
2. Reject a negative current quantity.
3. Reject a negative requested quantity.
4. Detect overflow before addition.
5. Leave the original quantity unchanged on failure.
6. Return an explicit success/failure status.
7. Make the caller check that status before displaying the result.

Start with `examples/status_codes.c`, then extend the operation to a product structure.

### Suggested implementation sequence

1. Write the function contract in plain language.
2. Implement the checks in the order they are needed.
3. Perform the calculation only after all checks pass.
4. Test normal values, zero, negative values, null pointers, and boundary values.
5. Confirm that failure does not partially modify the product.

## 11. Independent exercises

Complete the exercises in `exercises/README.md`. They progress from basic validation to robust resource handling.

## 12. Capstone connection

Improve the Inventory Management System by applying defensive programming to its existing modules:

- Validate product IDs, names, and quantities.
- Check every file operation and allocation.
- Prevent array-capacity and arithmetic overflow.
- Return meaningful status codes from module functions.
- Keep a failed operation from leaving records partially modified.
- Ensure all acquired resources are released on every exit path.

The project brief is in `project/README.md`.

## 13. Assessment checklist

You should be able to explain and demonstrate each item:

- [ ] Distinguish compile-time, link-time, runtime, and logical errors.
- [ ] Explain why checking only whether input looks numeric is insufficient.
- [ ] Parse an integer using `fgets` and `strtol`.
- [ ] Check a function's status return before using its output.
- [ ] Explain when `errno` is meaningful.
- [ ] Check pointers and buffer boundaries.
- [ ] Prevent signed integer overflow before arithmetic.
- [ ] Use a temporary pointer with `realloc`.
- [ ] Check allocation-size multiplication for overflow.
- [ ] Release files and memory on success and failure paths.

## GitHub deliverables

- `examples/`: focused, independently compilable demonstrations.
- `exercises/README.md`: independent practice tasks.
- `project/README.md`: capstone integration requirements.

**Completion status:** Publishing this material does not mark Day 21 as completed. Practical work and assessment remain pending until demonstrated.

---

## Lesson navigation

[← Day 20](../day-20/README.md) · [Day 22 →](../day-22/README.md)
