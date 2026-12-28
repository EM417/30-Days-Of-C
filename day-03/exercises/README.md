# Day 3 — Independent Exercises

Complete these exercises independently. Compile your programs with:

```powershell
gcc -std=c17 -Wall -Wextra -Wpedantic filename.c -o filename.exe
.\filename.exe
```

## Exercise 1 — Arithmetic operations

Create a program with two integer variables:

```c
int a = 25;
int b = 4;
```

Display addition, subtraction, multiplication, integer division, and modulo. Explain the results.

## Exercise 2 — Integer versus floating-point division

Calculate and display `10 / 3` and `10.0 / 3.0`. Explain why the results differ.

## Exercise 3 — Compound assignment

Start with `int quantity = 100;`. Add 25, subtract 10, multiply by 2, and divide by 5 using compound assignment operators. Record the value after every operation.

## Exercise 4 — Prefix and postfix

Predict and then execute:

```c
#include <stdio.h>

int main(void)
{
    int a = 5;
    int b = ++a;

    printf("a = %d\n", a);
    printf("b = %d\n", b);

    int x = 5;
    int y = x++;

    printf("x = %d\n", x);
    printf("y = %d\n", y);

    return 0;
}
```

Explain the difference between the results.

## Exercise 5 — Comparisons

Compare `stock_a = 50` and `stock_b = 30` using `==`, `!=`, `>`, `<`, `>=`, and `<=`. Explain each 0 or 1 result.

## Exercise 6 — Logical operators

Using `quantity = 25`, `minimum_stock = 5`, and `maximum_stock = 100`, write expressions to test:

1. Quantity is above minimum stock AND below maximum stock.
2. Quantity is zero OR negative.
3. Quantity is NOT equal to 25.

Display the results.

## Exercise 7 — Inventory calculation

Write a program using initial stock 120, sold products 35, received products 50, and unit price 250.75. Calculate remaining stock, updated stock, sales revenue, and whether updated stock is greater than 100.

## Exercise 8 — Operator precedence

Predict the results before executing:

```c
int a = 10 + 5 * 2;
int b = (10 + 5) * 2;
int c = 20 / 5 + 3;
int d = 20 / (5 + 3);
```

Execute the code and compare your predictions.

## Submission expectations

For each programming exercise, include:

- The complete source file.
- The compiler command used.
- The program output.
- A short explanation of your implementation and any errors you resolved.
