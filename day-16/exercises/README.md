# Day 16 Exercises — Recursion

Complete these independently. For every recursive function, identify the base case and explain how each call makes progress toward it.

## Level A — Understanding recursion

1. Explain recursion in your own words.
2. What is a base case?
3. What is a recursive case?
4. Explain why a recursive function needs a stopping condition.
5. Trace `countdown(4)` and list every function call.

## Level B — Mathematical recursion

6. Write a recursive function that calculates the sum of integers from 1 to N.
7. Write a recursive factorial function.
8. Write a recursive function that calculates the power of a number.
9. Write a recursive function that calculates the Nth Fibonacci number.

## Level C — Array recursion

10. Write a recursive function that finds the largest value in an array.
11. Write a recursive function that calculates the average of an array.
12. Write a recursive function that searches for a specified integer.
13. Write a recursive function that counts the number of positive elements in an array.

## Engineering challenge

Extend the Recursive Inventory Analyzer:

- Add a function that finds the product with the highest quantity.
- Add a function that calculates the total value of inventory.
- Add a function that counts products with zero stock.
- Add a function that displays products in reverse order.

For each function, document its base case, recursive case, and expected input constraints.

## Submission expectations

For each programming exercise, retain:
- The C source file.
- Successful compilation using `gcc -std=c17 -Wall -Wextra -Wpedantic`.
- Sample input and output where applicable.
- A short explanation of the base case and recursive progress.

Avoid testing extremely deep recursion. Consider integer overflow and input constraints in mathematical functions.
