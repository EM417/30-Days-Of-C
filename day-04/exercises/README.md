# Day 4 — Independent Exercises

Complete these exercises without copying the guided lab.

## Exercise 1 — Personal information

Write a program that asks the user for their age and displays it.

## Exercise 2 — Two numbers

Ask the user to enter two integers. Display both values and their sum.

## Exercise 3 — Product pricing

Ask the user to enter a product price using `double`. Display the price with two decimal places.

## Exercise 4 — Product registration

Ask the user for product ID, quantity, price, and category. Display all the entered information.

## Exercise 5 — Format specifiers

Write a program that declares one variable of each type: `int`, `float`, `double`, and `char`. Display each using the appropriate `printf()` format specifier.

## Exercise 6 — Input validation

Write a program that asks the user to enter an integer. Check the return value of `scanf()` and display an error message if the input is invalid.

## Exercise 7 — Inventory value

Ask the user for product quantity and price. Calculate and display:

`Inventory Value = Quantity × Price`

Display the result with two decimal places.

## Exercise 8 — Improve the registration program

Extend the guided lab to ask for the product's name using a bounded `%s` conversion. Display the name alongside the other information. This version accepts only a single-word product name.

## Submission expectations

For each programming exercise, include:

- The complete source file.
- The compiler command used.
- The program output.
- A short explanation of your implementation and any errors you resolved.

Compile with:

```powershell
gcc -std=c17 -Wall -Wextra -Wpedantic filename.c -o filename.exe
.\filename.exe
```
