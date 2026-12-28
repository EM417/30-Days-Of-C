# Day 2 — Independent Exercises

Complete these exercises independently. Compile your programs with:

```powershell
gcc -std=c17 -Wall -Wextra -Wpedantic filename.c -o filename.exe
.\filename.exe
```

## Exercise 1 — Explain the terms

Explain declaration, initialization, and assignment in your own words. Give a short C example of each.

## Exercise 2 — Select appropriate types

Choose a suitable introductory C type for each value and explain your choice:

1. Number of students in a class.
2. A one-letter category code.
3. A person's body weight in kilograms.
4. A measured distance.
5. Number of registered users.

State any assumptions that affect your choice.

## Exercise 3 — Diagnose the error

Consider:

```c
const double tax_rate = 0.18;
tax_rate = 0.20;
```

Explain why this code is invalid and show a corrected version that uses a new const object if a second rate is required.

## Exercise 4 — Identifier validation

For each identifier, state whether it is valid and explain why:

- `student_age`
- `2students`
- `student-name`
- `total_marks`
- `return`
- `productPrice`

## Exercise 5 — Student record

Write a program that declares and displays a student ID, age, a character grade, a floating-point average mark, and a const integer representing the maximum possible mark. Use suitable format specifiers.

## Exercise 6 — Inspect type sizes

Display `sizeof` for `char`, `short`, `int`, `long`, `long long`, `float`, and `double`. Use `%zu`. Record your output and explain why sizes may differ between implementations.

## Submission expectations

For each programming exercise, include:

- The complete source file.
- The compiler command used.
- The program output.
- A short explanation of your implementation and any errors you resolved.
