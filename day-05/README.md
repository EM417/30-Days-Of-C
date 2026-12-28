# Day 5 — Conditional Statements and Decision-Making in C

## Learning objectives

By the end of this lesson, you should be able to:

- Explain how a C program makes decisions.
- Use `if`, `if-else`, and `else-if` statements.
- Combine conditions with logical operators.
- Use nested conditions when a decision depends on another decision.
- Use `switch` for menu-style choices.
- Build an inventory status checker that classifies stock quantities.

## 1. Why programs need decisions

A program often needs to choose what to do based on the data it receives.

An inventory application, for example, should not treat every product quantity in the same way:

- A quantity of zero means the product is out of stock.
- A small positive quantity may mean critical stock.
- A larger quantity may mean the product is available.

Conditional statements allow a program to execute different instructions depending on whether a condition is true or false.

In C, the integer value `0` represents false in a condition. Any nonzero value represents true. Comparisons such as `quantity < 5` produce either `1` (true) or `0` (false).

## 2. The `if` statement

An `if` statement executes its body only when its condition is true.

```c
#include <stdio.h>

int main(void)
{
    int quantity = 3;

    if (quantity < 5)
    {
        printf("Low stock.\n");
    }

    return 0;
}
```

The condition is `quantity < 5`. Since `quantity` is 3, the condition is true and the message is printed.

If the condition were false, the body would be skipped.

## 3. The `if-else` statement

Use `else` when the program must choose between two paths.

```c
#include <stdio.h>

int main(void)
{
    int quantity = 10;

    if (quantity < 5)
    {
        printf("Low stock.\n");
    }
    else
    {
        printf("Stock available.\n");
    }

    return 0;
}
```

Exactly one of these two branches executes: the `if` branch when the condition is true, otherwise the `else` branch.

## 4. The `else-if` chain

An `else-if` chain lets a program test several alternatives. C evaluates the conditions from top to bottom and executes the body of the first true condition. The remaining branches are skipped.

```c
if (quantity == 0)
{
    printf("Out of stock.\n");
}
else if (quantity < 5)
{
    printf("Critical stock.\n");
}
else if (quantity <= 10)
{
    printf("Low stock.\n");
}
else
{
    printf("Stock available.\n");
}
```

The order matters. Checking `quantity == 0` first gives zero its own status instead of classifying it as critical stock. The later conditions only need to handle values that did not match an earlier branch.

## 5. Nested conditional statements

A nested conditional is a conditional statement inside another conditional statement. It is useful when a second decision should only be considered after the first condition is satisfied.

For example, a sale can be considered only if the product has stock. Then the requested quantity can be checked.

```c
if (stock_quantity > 0)
{
    if (requested_quantity > 0 &&
        requested_quantity <= stock_quantity)
    {
        printf("Sale approved.\n");
    }
    else
    {
        printf("Invalid requested quantity or insufficient stock.\n");
    }
}
else
{
    printf("Product unavailable.\n");
}
```

Both checks on the requested quantity matter: it must be greater than zero, and it must not exceed the available stock.

## 6. Logical operators

Logical operators combine or reverse conditions.

| Operator | Meaning | Example |
|---|---|---|
| `&&` | AND — both conditions must be true | `stock > 0 && requested > 0` |
| `||` | OR — at least one condition must be true | `quantity == 0 || quantity < 0` |
| `!` | NOT — reverses a condition's truth value | `!(quantity > 0)` |

Examples:

**AND:** approve a sale only when stock is available and the requested quantity is positive.

```c
if (stock_quantity > 0 && requested_quantity > 0)
{
    printf("The sale can be checked.\n");
}
```

**OR:** reject a quantity that is negative or exceeds the storage limit.

```c
if (quantity < 0 || quantity > 1000)
{
    printf("Invalid quantity.\n");
}
```

**NOT:** run a branch when a product is not available.

```c
if (!(quantity > 0))
{
    printf("Product unavailable.\n");
}
```

Use parentheses to make complex conditions easier to read. Do not rely on a reader having to mentally reconstruct operator precedence.

## 7. The `switch` statement

A `switch` statement is useful when one expression is compared against several fixed choices, such as an application menu.

```c
#include <stdio.h>

int main(void)
{
    int choice = 2;

    switch (choice)
    {
        case 1:
            printf("Add product\n");
            break;

        case 2:
            printf("View products\n");
            break;

        case 3:
            printf("Update stock\n");
            break;

        case 4:
            printf("Exit\n");
            break;

        default:
            printf("Invalid choice\n");
            break;
    }

    return 0;
}
```

Important points:

- The expression in `switch` is evaluated once.
- Each `case` identifies a constant choice.
- `break` exits the switch statement.
- Without `break`, execution continues into the next case (fall-through).
- `default` handles values that do not match any case. It is optional, but useful for handling invalid menu choices.

Use `if-else` when conditions involve ranges or more complex comparisons. Use `switch` when selecting among discrete fixed values.

## 8. Guided lab — Inventory Status Checker

We will now combine input, validation, and conditional logic.

### Requirements

The program must:

1. Ask the user for a product quantity.
2. Reject non-numeric input.
3. Reject negative quantities.
4. Classify valid quantities:
   - `0`: Out of stock.
   - `1–4`: Critical stock.
   - `5–10`: Low stock.
   - `11+`: Stock available.

### Complete program

Save this as `inventory_status.c`.

```c
#include <stdio.h>

int main(void)
{
    int quantity;

    printf("=== INVENTORY STATUS CHECKER ===\n");

    printf("Enter product quantity: ");

    if (scanf("%d", &quantity) != 1)
    {
        printf("Invalid input. Please enter a whole number.\n");
        return 1;
    }

    if (quantity < 0)
    {
        printf("Invalid stock quantity.\n");
    }
    else if (quantity == 0)
    {
        printf("Status: Out of stock.\n");
    }
    else if (quantity < 5)
    {
        printf("Status: Critical stock.\n");
    }
    else if (quantity <= 10)
    {
        printf("Status: Low stock.\n");
    }
    else
    {
        printf("Status: Stock available.\n");
    }

    return 0;
}
```

### Compile

Open a terminal in the directory containing the file and run:

```powershell
gcc -std=c17 -Wall -Wextra -Wpedantic inventory_status.c -o inventory_status.exe
```

### Run in PowerShell

```powershell
.\inventory_status.exe
```

### Test cases

| Input | Expected result |
|---:|---|
| `-2` | Invalid stock quantity |
| `0` | Out of stock |
| `3` | Critical stock |
| `8` | Low stock |
| `50` | Stock available |
| `hello` | Invalid input |

Run every test yourself. Compare the actual output with the expected result and investigate any difference.

## 9. Independent exercises

Complete these without copying the guided lab.

1. **Positive, negative, or zero:** Read an integer and report whether it is positive, negative, or zero.
2. **Even or odd:** Read an integer and use the remainder operator (`%`) to determine whether it is even or odd.
3. **Compare two integers:** Read two integers and report which is larger, or whether they are equal.
4. **Age eligibility:** Read an age and report whether the person is under 18 or 18 and above.
5. **Product quantity validation:** Read a quantity and accept it only when it is between 0 and 1000 inclusive. Reject values outside that range.
6. **Extended stock classification:** Classify quantities using these rules: 0 = out of stock; 1–4 = critical; 5–10 = low; 11–50 = normal; above 50 = high stock. Reject negative values.
7. **Sale approval:** Read available stock and requested quantity. Approve only when stock is greater than zero, requested quantity is greater than zero, and requested quantity does not exceed available stock.
8. **Inventory menu:** Use `switch` to handle these choices: 1 = Add product, 2 = View products, 3 = Update stock, 4 = Delete product, 5 = Exit. Print an invalid-choice message for any other value.

For each exercise, test normal values and boundary values. For example, when a valid range starts at 0, test -1, 0, and 1.

## 10. Connection to the Inventory Management System capstone

Conditional logic is a foundation of the capstone. The application will need to:

- Reject invalid product quantities.
- Identify products that are out of stock.
- Classify products that need replenishment.
- Approve or reject stock operations.
- Respond to user menu choices.

Day 6 introduces loops. Combining loops with today's conditions will allow the program to process multiple products and repeatedly display a menu.

## 11. Assessment checklist

Before considering the lesson understood, confirm that you can:

- [ ] Explain what a condition does.
- [ ] Write an `if` statement.
- [ ] Write an `if-else` statement.
- [ ] Build an `else-if` chain and explain why branch order matters.
- [ ] Explain and use nested conditions.
- [ ] Use `&&`, `||`, and `!`.
- [ ] Build a menu using `switch`, `case`, `break`, and `default`.
- [ ] Compile and run the inventory status checker.
- [ ] Complete the independent exercises and test boundary cases.

**Completion rule:** publishing this material records that the lesson is available. Day 5 remains in progress until the practical work and assessment have been completed and reviewed.

## Suggested repository structure

```text
day-05/
├── README.md
├── examples/
│   └── inventory_status.c
├── exercises/
│   └── README.md
└── project/
    └── README.md
```

---

## Lesson navigation

[← Day 4](../day-04/README.md) · [Day 6 →](../day-06/README.md)
