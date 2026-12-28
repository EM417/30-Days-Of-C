# Day 23 — Debugging, Assertions, and Sanitizers

**Phase:** IV — Software Engineering  
**Standard:** C17  
**Estimated time:** 3–4 hours  
**Capstone:** Inventory Management System

## 1. Learning objectives

By the end of this lesson, you should be able to:

1. Explain the difference between a compiler error, runtime error, and logical error.
2. Understand how a debugger helps investigate program execution.
3. Compile programs with debugging information using GCC.
4. Use GDB breakpoints, stepping, variable inspection, and call-stack inspection.
5. Use assertions to check internal program assumptions.
6. Understand runtime memory errors and undefined behaviour.
7. Use AddressSanitizer and UndefinedBehaviorSanitizer.
8. Develop a systematic debugging workflow.
9. Apply these techniques to the Inventory Management System.

## 2. Understanding software defects

A program can compile successfully and still be incorrect.

| Defect | Meaning | Example |
|---|---|---|
| Compilation error | Source code cannot be compiled successfully | Missing semicolon |
| Runtime error | Something goes wrong while executing | Invalid memory access |
| Logical error | Program executes but produces an incorrect result | Incorrect stock calculation |

### Example: logical error

```c
#include <stdio.h>

int main(void)
{
    int quantity = 10;
    int sold = 3;

    int remaining = quantity + sold;

    printf("Remaining stock: %d\\n", remaining);
    return 0;
}
```

The program compiles and executes, but the calculation is incorrect. We should subtract the sold quantity rather than add it:

```c
int remaining = quantity - sold;
```

A compiler cannot automatically understand every mistake in business logic. Debugging requires comparing what the program should do with what it actually does.

## 3. Introducing the debugger

A debugger lets us inspect a program while it executes. We can pause execution, inspect variables, and investigate function calls.

We'll use **GDB (GNU Debugger)**.

### 3.1 Compile with debugging information

```c
#include <stdio.h>

int calculate_total(int quantity, int price)
{
    return quantity * price;
}

int main(void)
{
    int quantity = 5;
    int price = 20;

    int total = calculate_total(quantity, price);

    printf("Total: %d\\n", total);
    return 0;
}
```

Compile with:

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -O0 main.c -o debug_demo.exe
```

- `-g`: includes debugging information.
- `-O0`: disables optimization, making source-level debugging easier while learning.

### 3.2 Start GDB

```bash
gdb ./debug_demo.exe
```

### 3.3 Essential GDB commands

| Command | Purpose |
|---|---|
| `break main` | Set a breakpoint at main |
| `break 10` | Set a breakpoint at line 10 |
| `run` | Start execution |
| `next` | Execute the next source line without stepping into a function |
| `step` | Execute the next line and enter a function when possible |
| `continue` | Resume execution |
| `print quantity` | Inspect a variable |
| `info locals` | Display local variables |
| `backtrace` | Display the current call stack |
| `list` | Display nearby source code |
| `quit` | Exit GDB |

Guided sequence:

```text
break main
run
next
next
print quantity
print price
step
backtrace
continue
quit
```

Observe how execution moves through the program. A debugger lets you inspect program state at a particular point in execution.

## 4. Breakpoints and the call stack

A breakpoint tells the debugger to pause when a particular location is reached.

For example:

```gdb
break calculate_total
```

When execution pauses inside the function, inspect its parameters:

```gdb
print quantity
print price
```

The call stack records the active chain of function calls. For example, if `main` calls `process_order`, which calls `calculate_total`, use:

```gdb
backtrace
```

This helps identify which calls led to the current execution point.

## 5. Assertions in C

An assertion checks whether a condition that the programmer expects to be true actually holds.

C provides assertions through:

```c
#include <assert.h>
```

Example:

```c
#include <assert.h>
#include <stdio.h>

int calculate_remaining(int available, int sold)
{
    assert(available >= 0);
    assert(sold >= 0);
    assert(sold <= available);

    return available - sold;
}

int main(void)
{
    int remaining = calculate_remaining(20, 5);
    printf("Remaining: %d\\n", remaining);
    return 0;
}
```

If an assertion fails, the program reports the failure and terminates.

### 5.1 Assertions versus input validation

| Assertions | Input validation |
|---|---|
| Check internal assumptions | Check external input |
| Help detect programming defects | Protect the program from invalid user data |
| Can be disabled using `NDEBUG` | Must remain active when validating input |

Example input validation:

```c
if (quantity < 0)
{
    printf("Invalid quantity.\\n");
    return 1;
}
```

Do not rely on assertions to validate ordinary user input. Assertions can be disabled when compiling with `NDEBUG`.

### 5.2 Inventory example

```c
#include <assert.h>

int reduce_stock(int available, int requested)
{
    assert(available >= 0);
    assert(requested >= 0);

    if (requested > available)
    {
        return -1;
    }

    return available - requested;
}
```

The assertions verify internal assumptions. The conditional handles an ordinary business rule.

## 6. Runtime errors and memory defects

C gives programmers substantial control over memory. That flexibility requires care.

```c
#include <stdlib.h>

int main(void)
{
    int *numbers = malloc(5 * sizeof(int));

    if (numbers == NULL)
    {
        return 1;
    }

    numbers[5] = 100;

    free(numbers);
    return 0;
}
```

The program allocates space for five integers. Valid indexes are 0, 1, 2, 3, and 4. Accessing `numbers[5]` is an out-of-bounds access and causes undefined behaviour.

It might crash, corrupt memory, or appear to work. The absence of a crash does not make it correct.

Other memory defects include buffer overflows, use-after-free, double-free, memory leaks, invalid pointer dereferencing, and uninitialized memory usage.

## 7. AddressSanitizer

AddressSanitizer (ASan) is a runtime memory-error detector supported by GCC and other compilers. It can detect several categories of memory errors, including out-of-bounds accesses and use-after-free.

Compile the preceding example:

```bash
gcc -std=c17 -Wall -Wextra -g -O0 -fsanitize=address out_of_bounds.c -o out_of_bounds.exe
```

Run:

```bash
./out_of_bounds.exe
```

ASan should report the invalid memory access. Read the report to identify the type of error and the source location.

## 8. UndefinedBehaviorSanitizer

UndefinedBehaviorSanitizer (UBSan) detects certain operations that violate C's rules and produce undefined behaviour.

```c
#include <limits.h>
#include <stdio.h>

int main(void)
{
    int value = INT_MAX;
    value = value + 1;

    printf("%d\\n", value);
    return 0;
}
```

Signed integer overflow is undefined behaviour in C.

Compile using:

```bash
gcc -std=c17 -Wall -Wextra -g -O0 -fsanitize=undefined signed_overflow.c -o overflow.exe
```

Run:

```bash
./overflow.exe
```

UBSan can report the signed integer overflow.

### 8.1 Combining sanitizers

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -O0 \\
    -fsanitize=address,undefined main.c -o application.exe
```

Sanitizers are useful during development and testing. Availability and behaviour depend on the GCC build and operating environment. If a Windows GCC distribution does not support a sanitizer, verify the compiler configuration rather than assuming the feature is available.

## 9. Choosing the right tool

| Tool | Primary purpose |
|---|---|
| GDB | Investigate execution and variable state |
| Assertions | Verify internal assumptions |
| AddressSanitizer | Detect memory-access defects |
| UndefinedBehaviorSanitizer | Detect certain undefined operations |
| Compiler warnings | Identify suspicious code during compilation |

These tools complement one another. None replaces careful testing or correct program design.

## 10. Guided practical lab — Debug an inventory application

Create:

```text
day-23-lab/
├── src/
│   └── main.c
├── Makefile
└── README.md
```

Starter program:

```c
#include <stdio.h>

int calculate_remaining(int available, int sold)
{
    return available + sold;
}

int main(void)
{
    int available = 20;
    int sold = 5;

    int remaining = calculate_remaining(available, sold);

    printf("Available: %d\\n", available);
    printf("Sold: %d\\n", sold);
    printf("Remaining: %d\\n", remaining);

    return 0;
}
```

Investigation tasks:

1. Identify the logical error.
2. Compile with `-g -O0`.
3. Set a breakpoint in `calculate_remaining`.
4. Inspect both parameters.
5. Step through the function and inspect its return value.
6. Correct the calculation.
7. Add assertions for internal assumptions.
8. Create a separate out-of-bounds example and investigate it with ASan.
9. Create a separate signed-overflow example and investigate it with UBSan.

## 11. Independent exercises

1. Compile a C program with and without `-g`. Explain the difference.
2. Set three breakpoints and investigate execution.
3. Use `next` and `step` and explain their difference.
4. Use `print` and `info locals` to inspect program state.
5. Use `backtrace` to investigate a nested function call.
6. Add assertions to a stock-management function.
7. Demonstrate why assertions should not replace user-input validation.
8. Create an out-of-bounds memory access and detect it with ASan.
9. Create a use-after-free defect and investigate the sanitizer report.
10. Create signed integer overflow and investigate it with UBSan.
11. Correct a logical error using GDB and source-code inspection.
12. Compile a small program using both AddressSanitizer and UndefinedBehaviorSanitizer.

## 12. Capstone integration — Inventory Management System

Introduce a systematic debugging and testing workflow into the existing modular application.

Required improvements:

1. Compile with debugging information.
2. Enable useful compiler warnings.
3. Investigate defects using GDB.
4. Add assertions where internal invariants need to be checked.
5. Run memory-safety checks with AddressSanitizer.
6. Run undefined-behaviour checks with UBSan.
7. Record discovered defects and their corrections.

Suggested development flags:

```makefile
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic \\
         -Wconversion -Wshadow -g -O0 \\
         -fsanitize=address,undefined
```

Use sanitizer flags only when supported by the installed toolchain. Separate development and normal build configurations when appropriate.

## 13. Assessment checklist

- [ ] Explain compilation, runtime, and logical errors.
- [ ] Compile a program with debugging information.
- [ ] Start and navigate GDB.
- [ ] Set and use breakpoints.
- [ ] Inspect variables and function parameters.
- [ ] Explain the call stack.
- [ ] Use assertions appropriately.
- [ ] Explain why assertions are not input validation.
- [ ] Detect an out-of-bounds access with ASan.
- [ ] Detect undefined behaviour with UBSan.
- [ ] Correct a logical defect.
- [ ] Apply debugging tools to the inventory application.

## Completion policy

Publishing this lesson does not mark Day 23 as completed. Practical work, exercises, and assessment remain pending.

---

## Lesson navigation

[← Day 22](../day-22/README.md) · [Day 24 →](../day-24/README.md)
