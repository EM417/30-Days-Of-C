# Day 6 — Independent Exercises

Complete these exercises without copying the guided program. Use C17 and compile with warnings enabled.

## Exercises

1. **Counting:** Write a `for` loop that displays numbers from 1 to 20.
2. **Even numbers:** Display all even numbers between 1 and 50.
3. **Summation:** Ask the user for a number `n`, then calculate the sum of integers from 1 to `n`.
4. **Multiplication table:** Ask for a number and display its multiplication table from 1 to 10.
5. **Product registration:** Use a `while` loop to accept five product quantities and display each one.
6. **Menu repetition:** Use a `do-while` loop to display a menu repeatedly until the user selects Exit.
7. **Skipping invalid values:** Use `continue` to skip negative quantities while processing a sequence of product quantities. Display only valid quantities.
8. **Total inventory:** Ask how many products the user wants to register, accept their quantities, and calculate the total quantity using a loop.

## Additional challenge

Build a program that:

- Accepts quantities for 10 products.
- Calculates the total quantity.
- Counts how many products are out of stock.
- Counts how many products have critical stock.
- Displays a final inventory summary.

Do not use arrays yet. Arrays are introduced on Day 8.

## Testing requirements

For every exercise:

- Test ordinary valid inputs.
- Test boundary values where relevant.
- Test invalid values where relevant.
- Record the inputs and observed outputs.
- Explain which loop you selected and why.

Compile with warnings enabled:

```powershell
gcc -std=c17 -Wall -Wextra -Wpedantic your_file.c -o your_file.exe
```

A program is not complete merely because it compiles. Confirm that its behavior matches the requirements.
