# Day 6 — Loops and Iteration in C

## 1. Learning objectives

By the end of this lesson, you should be able to:

1. Explain why programs need loops.
2. Use a `while` loop.
3. Use a `do-while` loop.
4. Use a `for` loop.
5. Understand loop initialization, conditions, and updates.
6. Use `break` and `continue`.
7. Build nested loops.
8. Process multiple product records using iteration.

## 2. Why do programs need loops?

Imagine that you are building an inventory application and want the program to register five products.

Without loops, you might write:

```c
printf("Enter product 1: ");
scanf("%d", &product1);

printf("Enter product 2: ");
scanf("%d", &product2);

printf("Enter product 3: ");
scanf("%d", &product3);

printf("Enter product 4: ");
scanf("%d", &product4);

printf("Enter product 5: ");
scanf("%d", &product5);
```

This repeats almost identical instructions. If you needed to register 100 products, writing the same instructions 100 times would be inefficient and difficult to maintain.

A **loop** allows a program to execute a block of instructions repeatedly while a condition remains satisfied or until a stopping condition is reached.

C provides three primary loop structures:

- `while`
- `do-while`
- `for`

## 3. The `while` loop

A `while` loop repeats a block of instructions as long as its condition is true.

### Syntax

```c
while (condition)
{
    // Instructions to repeat
}
```

### Example

```c
#include <stdio.h>

int main(void)
{
    int count = 1;

    while (count <= 5)
    {
        printf("%d\\n", count);

        count++;
    }

    return 0;
}
```

Output:

```text
1
2
3
4
5
```

How it works:

- `int count = 1;` initializes the variable.
- `count <= 5` determines whether the loop should continue.
- `printf()` displays the current value.
- `count++` increases the value by one.

The loop repeats until `count` becomes 6. At that point, the condition is false and the loop stops.

**Important:** If you forget to update the variable or otherwise change the condition, the loop might never terminate. This is called an infinite loop.

### Inventory example

Register three products using one repeated block:

```c
#include <stdio.h>

int main(void)
{
    int count = 1;
    int quantity;

    while (count <= 3)
    {
        printf("Enter quantity for product %d: ", count);
        scanf("%d", &quantity);

        printf("Recorded quantity: %d\\n", quantity);

        count++;
    }

    return 0;
}
```

## 4. The `do-while` loop

The `do-while` loop is similar to `while`, but it has one important difference: **the instructions execute at least once before the condition is checked.**

### Syntax

```c
do
{
    // Instructions to execute
}
while (condition);
```

Notice the semicolon after the condition.

### Example

```c
#include <stdio.h>

int main(void)
{
    int count = 1;

    do
    {
        printf("%d\\n", count);

        count++;

    } while (count <= 5);

    return 0;
}
```

Output:

```text
1
2
3
4
5
```

### Understanding the difference

With a `while` loop, a false condition prevents the body from executing:

```c
int count = 10;

while (count <= 5)
{
    printf("Hello\\n");
}
```

Nothing is printed.

With a `do-while` loop:

```c
int count = 10;

do
{
    printf("Hello\\n");

} while (count <= 5);
```

The output is:

```text
Hello
```

The body executes before the condition is evaluated.

### When is `do-while` useful?

It is useful for menu-driven applications where the user should see the menu at least once.

```c
#include <stdio.h>

int main(void)
{
    int choice;

    do
    {
        printf("\\n=== INVENTORY MENU ===\\n");
        printf("1. Add product\\n");
        printf("2. View products\\n");
        printf("3. Exit\\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

    } while (choice != 3);

    printf("Application closed.\\n");

    return 0;
}
```

The menu continues to appear until the user chooses 3.

## 5. The `for` loop

A `for` loop is particularly useful when you know how many times you want to repeat an operation.

### Syntax

```c
for (initialization; condition; update)
{
    // Instructions to repeat
}
```

It has three components:

| Component | Purpose |
|---|---|
| Initialization | Establishes the starting value |
| Condition | Determines whether the loop continues |
| Update | Changes the value after each iteration |

### Example

```c
#include <stdio.h>

int main(void)
{
    for (int count = 1; count <= 5; count++)
    {
        printf("%d\\n", count);
    }

    return 0;
}
```

Output:

```text
1
2
3
4
5
```

The `for` loop combines initialization, condition, and update in one statement.

### Inventory example

```c
#include <stdio.h>

int main(void)
{
    int quantity;

    for (int product = 1; product <= 5; product++)
    {
        printf("Enter quantity for product %d: ", product);
        scanf("%d", &quantity);

        printf("Recorded quantity: %d\\n", quantity);
    }

    return 0;
}
```

Five products are processed without writing five separate input blocks.

## 6. Comparing the three loops

| Feature | `while` | `do-while` | `for` |
|---|---|---|---|
| Condition checked | Before body | After body | Before body |
| Minimum executions | Zero | One | Zero |
| Initialization | Usually separate | Usually separate | In loop header |
| Update | Usually in body | Usually in body | In loop header |
| Typical use | Condition-controlled repetition | At least one execution | Known repetition count |

The loops can often solve the same problem. Choose the one that makes the intended repetition easiest to understand.

## 7. The `break` statement

The `break` statement immediately terminates the nearest enclosing loop.

```c
#include <stdio.h>

int main(void)
{
    for (int count = 1; count <= 10; count++)
    {
        if (count == 5)
        {
            break;
        }

        printf("%d\\n", count);
    }

    return 0;
}
```

Output:

```text
1
2
3
4
```

When `count` reaches 5, `break` terminates the loop.

In an inventory workflow, a loop might use `break` when the user chooses to stop entering products.

## 8. The `continue` statement

Unlike `break`, `continue` does not terminate the loop. It skips the remaining instructions in the current iteration and proceeds to the next iteration.

```c
#include <stdio.h>

int main(void)
{
    for (int count = 1; count <= 5; count++)
    {
        if (count == 3)
        {
            continue;
        }

        printf("%d\\n", count);
    }

    return 0;
}
```

Output:

```text
1
2
4
5
```

The value 3 is skipped, but the loop continues.

- `break`: exits the loop completely.
- `continue`: skips the current iteration and continues with the next one.

## 9. Nested loops

A nested loop is a loop inside another loop.

```c
#include <stdio.h>

int main(void)
{
    for (int row = 1; row <= 3; row++)
    {
        for (int column = 1; column <= 3; column++)
        {
            printf("* ");
        }

        printf("\\n");
    }

    return 0;
}
```

Output:

```text
* * *
* * *
* * *
```

The outer loop controls the rows. The inner loop controls the columns. For every iteration of the outer loop, the inner loop executes completely.

### Inventory application connection

Imagine an organization with multiple departments, each containing several products. A nested loop could be used to process products department by department.

We will explore this more deeply when we study arrays and structures.

## 10. Guided lab — Multi-Product Inventory Processor

Now combine today's concepts into one working program.

### Requirements

The program must:

1. Ask how many products the user wants to register.
2. Reject a product count outside the range 1–100.
3. Accept the quantity of each product.
4. Reject negative quantities.
5. Display each valid product's quantity and stock status.
6. Calculate the total quantity across all products.
7. Display the total at the end.

### Complete program

Save this as `inventory_processor.c`.

```c
#include <stdio.h>

int main(void)
{
    int product_count;
    int quantity;
    int total_quantity = 0;

    printf("=== INVENTORY PROCESSOR ===\\n");

    printf("How many products do you want to register? ");

    if (scanf("%d", &product_count) != 1)
    {
        printf("Invalid input.\\n");
        return 1;
    }

    if (product_count < 1 || product_count > 100)
    {
        printf("Product count must be between 1 and 100.\\n");
        return 1;
    }

    for (int product = 1; product <= product_count; product++)
    {
        printf("\\nEnter quantity for product %d: ", product);

        if (scanf("%d", &quantity) != 1)
        {
            printf("Invalid input.\\n");
            return 1;
        }

        if (quantity < 0)
        {
            printf("Negative quantities are not allowed.\\n");
            return 1;
        }

        total_quantity += quantity;

        printf("Product %d quantity: %d\\n", product, quantity);

        if (quantity == 0)
        {
            printf("Status: Out of stock.\\n");
        }
        else if (quantity < 5)
        {
            printf("Status: Critical stock.\\n");
        }
        else if (quantity <= 10)
        {
            printf("Status: Low stock.\\n");
        }
        else
        {
            printf("Status: Stock available.\\n");
        }
    }

    printf("\\n=== INVENTORY SUMMARY ===\\n");
    printf("Products registered: %d\\n", product_count);
    printf("Total units in inventory: %d\\n", total_quantity);

    return 0;
}
```

### Example execution

```text
=== INVENTORY PROCESSOR ===

How many products do you want to register? 3

Enter quantity for product 1: 2
Product 1 quantity: 2
Status: Critical stock.

Enter quantity for product 2: 8
Product 2 quantity: 8
Status: Low stock.

Enter quantity for product 3: 20
Product 3 quantity: 20
Status: Stock available.

=== INVENTORY SUMMARY ===
Products registered: 3
Total units in inventory: 30
```

### Compile

```powershell
gcc -std=c17 -Wall -Wextra -Wpedantic inventory_processor.c -o inventory_processor.exe
```

### Run in PowerShell

```powershell
.\\inventory_processor.exe
```

### Understand the accumulator

Consider this line:

```c
total_quantity += quantity;
```

It is equivalent to:

```c
total_quantity = total_quantity + quantity;
```

Every time the loop processes a product, its quantity is added to the running total.

This is called an **accumulator pattern**. It is a fundamental technique in programming and data processing.

## 11. Independent exercises

Complete these exercises without copying the guided program.

1. **Counting:** Write a `for` loop that displays numbers from 1 to 20.
2. **Even numbers:** Display all even numbers between 1 and 50.
3. **Summation:** Ask the user for a number `n`, then calculate the sum of integers from 1 to `n`.
4. **Multiplication table:** Ask for a number and display its multiplication table from 1 to 10.
5. **Product registration:** Use a `while` loop to accept five product quantities and display each one.
6. **Menu repetition:** Use a `do-while` loop to display a menu repeatedly until the user selects Exit.
7. **Skipping invalid values:** Use `continue` to skip negative quantities while processing a sequence of product quantities. Display only valid quantities.
8. **Total inventory:** Ask how many products the user wants to register, accept their quantities, and calculate the total quantity using a loop.

### Additional challenge

Build a program that:

- Accepts quantities for 10 products.
- Calculates the total quantity.
- Counts how many products are out of stock.
- Counts how many products have critical stock.
- Displays a final inventory summary.

Do not use arrays yet. We will study arrays on Day 8.

## 12. Capstone connection

Today's work brings us to the first milestone of the Inventory Management System.

We now have the ability to:

- Accept information for multiple products.
- Repeat operations without duplicating code.
- Validate product quantities.
- Classify stock levels.
- Calculate inventory totals.
- Repeat menu operations.

The next phase introduces functions, arrays, strings, structures, and pointers. Those concepts will allow us to organize the inventory program into a more maintainable application.

## 13. Assessment checklist

Before considering Day 6 complete, you should be able to:

- [ ] Explain what a loop is and why it is useful.
- [ ] Write a `while` loop.
- [ ] Write a `do-while` loop.
- [ ] Write a `for` loop.
- [ ] Explain initialization, condition, and update.
- [ ] Explain the difference between the three loop types.
- [ ] Use `break` and `continue`.
- [ ] Explain how nested loops execute.
- [ ] Explain the accumulator pattern.
- [ ] Build and run the Multi-Product Inventory Processor.
- [ ] Complete the independent exercises.

**Completion rule:** Day 6 is not complete just because the lesson is published. We must implement the program, review your exercises, and assess your understanding.

## 14. Repository structure

```text
day-06/
├── README.md
├── examples/
│   └── inventory_processor.c
├── exercises/
│   └── README.md
└── project/
    └── README.md
```

---

## Lesson navigation

[← Day 5](../day-05/README.md) · [Day 7 →](../day-07/README.md)
