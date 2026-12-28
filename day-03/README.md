# Day 3 — Operators and Expressions in C

**Standard:** C17  
**Environment:** Windows, VS Code, GCC  
**Suggested time:** 3–4 hours  
**Capstone:** Inventory Management System

## 1. Learning objectives

By the end of this lesson, you should be able to:

- Understand what operators and operands are.
- Perform arithmetic operations in C.
- Use comparison operators to compare values.
- Use logical operators to combine conditions.
- Understand assignment and compound assignment operators.
- Apply operator precedence and parentheses.
- Recognize integer division and the modulo operator.
- Build simple inventory calculations.

## 2. What is an operator?

An operator is a symbol that tells the computer to perform an operation on one or more values.

An operand is the value on which an operator acts.

Consider:

```c
int total = 10 + 5;
```

Here:

- `10` and `5` are operands.
- `+` is the operator.
- `10 + 5` is an expression.
- `15` is the resulting value.
- `total` stores that value.

Operators allow programs to calculate, compare, and make decisions using data.

## 3. Arithmetic operators

Arithmetic operators perform mathematical calculations.

| Operator | Operation | Example | Result |
|---|---|---|---:|
| `+` | Addition | `10 + 5` | 15 |
| `-` | Subtraction | `10 - 5` | 5 |
| `*` | Multiplication | `10 * 5` | 50 |
| `/` | Division | `10 / 5` | 2 |
| `%` | Remainder (modulo) | `10 % 3` | 1 |

### Addition

```c
int price = 100;
int delivery_fee = 20;

int total = price + delivery_fee;
```

The resulting `total` is 120.

### Subtraction

```c
int stock = 50;
int sold = 12;

int remaining = stock - sold;
```

The resulting `remaining` is 38.

### Multiplication

```c
int quantity = 5;
double price = 20.50;

double total = quantity * price;
```

The resulting `total` is 102.50.

### Division

```c
int total_items = 20;
int boxes = 4;

int items_per_box = total_items / boxes;
```

The result is 5.

**Important: integer division**

Consider:

```c
int result = 10 / 3;
```

The result is `3`, not `3.333333`. When both operands are integers, C performs integer division and discards the fractional part.

To obtain a floating-point result:

```c
double result = 10.0 / 3.0;
```

### Modulo

Modulo returns the remainder after integer division.

```c
int result = 10 % 3;
```

The result is `1`.

Practical applications include determining whether a number is even or odd, distributing products into equal-sized groups, and finding the remainder after packing.

```c
int products = 23;
int box_capacity = 5;

int remaining = products % box_capacity;
```

There are 3 products left after filling complete boxes.

The modulo operator is defined for integer operands. Do not use a zero divisor with division or modulo; that produces undefined behavior.

## 4. Assignment operators

Assignment operators store values in variables.

The basic assignment operator is:

```c
int quantity = 10;
quantity = 20;
```

After the second statement, `quantity` contains 20.

C also provides compound assignment operators.

| Operator | Equivalent expression |
|---|---|
| `+=` | `quantity = quantity + 5` |
| `-=` | `quantity = quantity - 5` |
| `*=` | `quantity = quantity * 2` |
| `/=` | `quantity = quantity / 2` |
| `%=` | `quantity = quantity % 3` |

Example:

```c
int quantity = 10;

quantity += 5;
```

The new quantity is 15.

These operators are useful when updating inventory quantities.

## 5. Increment and decrement operators

C provides two operators for increasing or decreasing a value by one.

| Operator | Meaning |
|---|---|
| `++` | Increase by one |
| `--` | Decrease by one |

Example:

```c
int quantity = 10;

quantity++;
```

The value becomes 11. Similarly, `quantity--;` decreases it by one.

### Prefix and postfix

There are two forms:

```c
++quantity;
quantity++;
```

Both increase `quantity` by one. They differ when used inside a larger expression.

**Prefix:**

```c
int a = 5;
int b = ++a;
```

First, `a` becomes 6. Then its new value is assigned to `b`.

- `a = 6`
- `b = 6`

**Postfix:**

```c
int a = 5;
int b = a++;
```

The old value of `a` is used in the expression, then `a` is increased.

- `a = 6`
- `b = 5`

For now, understand the distinction without writing complicated expressions that modify the same variable multiple times.

## 6. Comparison operators

Comparison operators compare two values and produce an integer result:

- `1` represents true.
- `0` represents false.

| Operator | Meaning | Example |
|---|---|---|
| `==` | Equal to | `10 == 10` |
| `!=` | Not equal to | `10 != 5` |
| `>` | Greater than | `10 > 5` |
| `<` | Less than | `5 < 10` |
| `>=` | Greater than or equal to | `10 >= 10` |
| `<=` | Less than or equal to | `5 <= 10` |

Example:

```c
int quantity = 15;

int result = quantity > 10;

printf("%d\n", result);
```

Output:

```text
1
```

The expression is true because 15 is greater than 10.

**A common beginner mistake:**

```c
quantity = 10;
```

This assigns a value.

```c
quantity == 10;
```

This compares two values. Assignment and equality comparison are different operations.

## 7. Logical operators

Logical operators allow us to combine or reverse conditions.

| Operator | Meaning |
|---|---|
| `&&` | Logical AND |
| `||` | Logical OR |
| `!` | Logical NOT |

### Logical AND

Both conditions must be true.

```c
int quantity = 15;

int result = quantity > 0 && quantity < 100;
```

The result is true because both conditions are satisfied.

### Logical OR

At least one condition must be true.

```c
int quantity = 0;

int result = quantity == 0 || quantity < 0;
```

The result is true because the first condition is true.

### Logical NOT

Reverses a logical value.

```c
int available = 0;

int result = !available;
```

The result is true.

### Truth table

| A | B | A && B | A || B |
|---:|---:|---:|---:|
| 0 | 0 | 0 | 0 |
| 0 | 1 | 0 | 1 |
| 1 | 0 | 0 | 1 |
| 1 | 1 | 1 | 1 |

These operators become especially important on Day 5 when we introduce conditional statements.

**Short-circuit evaluation**

C does not always evaluate both operands:

- With `&&`, if the left operand is false, the right operand is not evaluated.
- With `||`, if the left operand is true, the right operand is not evaluated.

This matters when evaluating the right-hand expression could have side effects or be unsafe.

## 8. Operator precedence

An expression can contain several operators.

Consider:

```c
int result = 10 + 5 * 2;
```

The result is 20, not 30, because multiplication has higher precedence than addition.

1. `5 * 2` = 10
2. `10 + 10` = 20

Parentheses allow us to control the order:

```c
int result = (10 + 5) * 2;
```

Now the result is 30.

### Simplified precedence reference

From higher to lower precedence:

| Operators | Category |
|---|---|
| `++`, `--` (prefix), unary `+`, unary `-`, `!` | Unary |
| `*`, `/`, `%` | Multiplicative |
| `+`, `-` | Additive |
| `<`, `<=`, `>`, `>=` | Relational |
| `==`, `!=` | Equality |
| `&&` | Logical AND |
| `||` | Logical OR |
| `=`, `+=`, `-=`, `*=`, `/=` | Assignment |

Use parentheses when they make your intention clearer. Do not rely on memorizing every precedence rule.

## 9. Guided lab — Inventory calculations

We will combine operators to perform basic inventory calculations.

Create a file named `inventory_calculations.c`:

```c
#include <stdio.h>

int main(void)
{
    int initial_stock = 50;
    int sold_products = 12;
    int received_products = 20;

    double product_price = 750.50;

    int remaining_stock = initial_stock - sold_products;

    int updated_stock = remaining_stock + received_products;

    double sales_revenue = sold_products * product_price;

    int stock_condition = updated_stock > 10;

    printf("Initial stock: %d\n", initial_stock);
    printf("Sold products: %d\n", sold_products);
    printf("Remaining stock: %d\n", remaining_stock);
    printf("Received products: %d\n", received_products);
    printf("Updated stock: %d\n", updated_stock);

    printf("Sales revenue: %.2f\n", sales_revenue);

    printf("Stock above 10: %d\n", stock_condition);

    return 0;
}
```

### Expected output

```text
Initial stock: 50
Sold products: 12
Remaining stock: 38
Received products: 20
Updated stock: 58
Sales revenue: 9006.00
Stock above 10: 1
```

### Compile and execute on Windows

Compile:

```powershell
gcc -std=c17 -Wall -Wextra -Wpedantic inventory_calculations.c -o inventory_calculations.exe
```

Run:

```powershell
.\inventory_calculations.exe
```

### Understand the calculation

Our program performs four operations:

1. Subtracts sold products from initial stock.
2. Adds newly received products.
3. Multiplies sold quantity by product price.
4. Compares updated stock against a threshold.

This is the foundation of inventory computation.

## 10. Independent exercises

Do not simply copy the guided lab. Solve these independently.

### Exercise 1 — Arithmetic operations

Create a program with two integer variables:

```c
int a = 25;
int b = 4;
```

Display the results of addition, subtraction, multiplication, integer division, and modulo. Explain why division and modulo produce their respective results.

### Exercise 2 — Integer versus floating-point division

Write a program that calculates `10 / 3` and `10.0 / 3.0`. Display both results and explain the difference.

### Exercise 3 — Compound assignment

Start with:

```c
int quantity = 100;
```

Perform these operations sequentially:

1. Add 25.
2. Subtract 10.
3. Multiply by 2.
4. Divide by 5.

Use compound assignment operators. Record the value after every operation.

### Exercise 4 — Prefix and postfix

Predict the output before executing:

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

Explain the difference between the two results.

### Exercise 5 — Comparisons

Create a program that compares:

```c
int stock_a = 50;
int stock_b = 30;
```

Display the results of `stock_a == stock_b`, `stock_a != stock_b`, `stock_a > stock_b`, `stock_a < stock_b`, `stock_a >= stock_b`, and `stock_a <= stock_b`.

Explain why each expression returns 0 or 1.

### Exercise 6 — Logical operators

Create three integer variables:

```c
int quantity = 25;
int minimum_stock = 5;
int maximum_stock = 100;
```

Write expressions to check:

1. Whether quantity is above minimum stock AND below maximum stock.
2. Whether quantity is equal to zero OR negative.
3. Whether quantity is NOT equal to 25.

Display the results.

### Exercise 7 — Inventory calculation

Write a program that calculates:

- Initial stock: 120 units.
- Sold products: 35 units.
- Newly received products: 50 units.
- Product price: 250.75.

Calculate remaining stock after sales, updated stock after receiving products, revenue generated by sales, and whether updated stock is greater than 100. Use suitable data types and format specifiers.

### Exercise 8 — Operator precedence

Without running the code initially, predict the results:

```c
int a = 10 + 5 * 2;
int b = (10 + 5) * 2;
int c = 20 / 5 + 3;
int d = 20 / (5 + 3);
```

Then execute the program and compare your predictions with the actual results.

## 11. Capstone connection

Our Inventory Management System is moving from storing information to processing it.

| Input | Value |
|---|---:|
| Initial stock | 50 |
| Products sold | 12 |
| Products received | 20 |
| Unit price | 750.50 |

The calculations produce:

| Calculated value | Result |
|---|---:|
| Remaining stock | 38 units |
| Updated stock | 58 units |
| Sales revenue | 9,006.00 |

Later, we will combine these calculations with variables and data types (Day 2), conditional statements (Day 5), loops (Day 6), functions (Day 7), and arrays and structures (Days 8 and 10).

Eventually, these operations will become reusable functions in our inventory application.

## 12. Assessment checklist

Before considering Day 3 complete, you should be able to:

- [ ] Explain operators, operands, and expressions.
- [ ] Use all five basic arithmetic operators.
- [ ] Explain integer division and modulo.
- [ ] Use assignment and compound assignment.
- [ ] Explain prefix and postfix increment.
- [ ] Compare values using relational and equality operators.
- [ ] Combine conditions using logical operators.
- [ ] Explain operator precedence.
- [ ] Complete the inventory calculation program independently.
- [ ] Solve and explain the independent exercises.

**Completion rule:** Publishing this lesson does not complete Day 3. Practical work, exercise review, and demonstrated understanding are still required.

---

## Lesson navigation

[← Day 2](../day-02/README.md) · [Day 4 →](../day-04/README.md)
