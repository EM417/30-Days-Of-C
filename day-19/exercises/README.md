# Day 19 — Independent Exercises

Complete these exercises without copying the guided example line by line. Write down your reasoning and compile each program with warnings enabled.

## Exercise 1 — Explain the file roles

In your own words, explain the difference between a `.c` file and a `.h` file. Give two examples of declarations that belong in a header.

## Exercise 2 — Declaration and definition

Write a function prototype for a function named `multiply` that accepts two integers and returns an integer. Then implement it in a separate source file.

## Exercise 3 — Create a header

Create `calculator.h` with header guards and declarations for `add`, `subtract`, and `multiply`.

## Exercise 4 — Implement a module

Implement the three calculator functions in `calculator.c`. Include the header in the implementation file.

## Exercise 5 — Build a multi-file program

Create `main.c` that includes `calculator.h` and calls all three functions. Compile and link the two source files into one executable.

## Exercise 6 — Header guards

Temporarily remove the guard from a header that defines a structure. Include it through two headers in one source file. Observe the compiler diagnostic, then restore the guard. Explain what happened.

## Exercise 7 — Macro substitution

Define a macro named `MAX_ITEMS` with value 50 and use it in a small program. Explain why a macro is not the same as a typed `const int` object.

## Exercise 8 — Conditional compilation

Add a `DEBUG_MODE` macro and use `#ifdef` to print a diagnostic message only when the macro is defined. Build once with the macro enabled and once without it.

## Exercise 9 — Product module

Extend the guided product module with a function that returns whether a product is valid. Decide whether that function should be public or private, and justify your decision.

## Exercise 10 — Diagnose a linker error

Compile `main.c` without the source file that defines a function it calls. Record the linker error. Then compile and link all required source files and explain the difference.

## Submission evidence

For each exercise, keep the source files and a short note describing what you learned. Include the exact build command and any compiler diagnostics you had to resolve.
