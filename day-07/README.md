# Day 7 — Functions, Parameters and Return Values in C

## 1. Learning objectives

By the end of this lesson, you should be able to:

1. Explain what a function is and why it is useful.
2. Define and call functions.
3. Understand function declarations and definitions.
4. Use parameters and arguments.
5. Return values from functions.
6. Understand `void` functions.
7. Understand local variables and scope.
8. Explain how C passes arguments to functions.
9. Divide a program into reusable functional components.

## 2. Why do we need functions?

Imagine that we are developing our Inventory Management System. The application needs to validate product quantities, calculate inventory totals, classify stock levels, display product information, and display inventory summaries.

Without functions, we might place all these operations inside `main()`. As the application grows, `main()` becomes longer and more difficult to understand.

Functions allow us to divide a program into smaller tasks. Each function has a specific responsibility.

This is an example of **separation of concerns**: dividing a program into components with distinct responsibilities.

A modular inventory application might contain:

| Function | Responsibility |
|---|---|
| `is_valid_quantity()` | Checks whether a quantity is permitted |
| `display_stock_status()` | Classifies and displays a stock status |
| `calculate_total()` | Calculates a total |
| `display_summary()` | Presents the final summary |

## 3. Understanding a function

Let's begin with a simple example.

```c
#include <stdio.h>

void greet(void)
{
    printf("Welcome to the Inventory System!\n");
}

int main(void)
{
    greet();

    return 0;
}
```

Output:

```text
Welcome to the Inventory System!
```

Examine the function:

```c
void greet(void)
{
    printf("Welcome to the Inventory System!\n");
}
```

| Part | Meaning |
|---|---|
| First `void` | Return type: the function returns no value |
| `greet` | Function name |
| `void` inside parentheses | The function accepts no parameters |

The function body contains the instructions that execute when the function is called.

### Calling a function

Inside `main()`:

```c
greet();
```

This is a function call. When C reaches this instruction, it executes the body of `greet()` and then returns to the point after the function call.

**Remember:**

- Defining a function describes what it does.
- Calling a function asks it to execute.

## 4. Functions with parameters

Our previous function always printed the same message. What if we wanted to greet different users?

We can use parameters.

A **parameter** is a variable declared in a function's parameter list. It allows a function to receive information from the code that calls it.

```c
#include <stdio.h>

void greet_user(char username[])
{
    printf("Welcome, %s!\n", username);
}

int main(void)
{
    greet_user("Alex");
    greet_user("Jordan");

    return 0;
}
```

Output:

```text
Welcome, Alex!
Welcome, Jordan!
```

Here:

- `username` is the function parameter.
- `"Alex"` and `"Jordan"` are arguments supplied in the function calls.

We will study character arrays and strings more deeply on Day 9. For now, understand that this example allows a function to receive different text values.

### Parameters versus arguments

```c
void display_quantity(int quantity)
```

Here, `quantity` is a parameter.

```c
display_quantity(25);
```

Here, `25` is an argument.

The parameter receives the value supplied by the argument.

## 5. Functions with multiple parameters

A function can receive multiple pieces of information.

For example, imagine that we want to calculate the total value of a product's inventory.

[
\text{Total Value} = \text{Quantity} \times \text{Unit Price}
]

```c
#include <stdio.h>

double calculate_inventory_value(int quantity, double unit_price)
{
    return quantity * unit_price;
}

int main(void)
{
    double total;

    total = calculate_inventory_value(10, 250.50);

    printf("Inventory value: %.2f\n", total);

    return 0;
}
```

Output:

```text
Inventory value: 2505.00
```

The function receives an integer quantity and a double-precision unit price, multiplies them, and returns the result.

## 6. Understanding return values

A function does not always need to print something. Sometimes its job is to calculate something and give the result back to the caller.

Consider:

```c
int calculate_sum(int a, int b)
{
    return a + b;
}
```

The function receives two integer arguments, adds them, and returns the result.

We can call it like this:

```c
int result = calculate_sum(10, 20);
```

Now `result` contains `30`.

### The return type

The return type specifies the type of value a function returns.

| Return type | Meaning |
|---|---|
| `int` | Returns an integer |
| `double` | Returns a double |
| `char` | Returns a character |
| `void` | Returns no value |

Examples:

```c
int get_product_count(void)
{
    return 5;
}

double calculate_average(double total, int count)
{
    return total / count;
}
```

The first function returns an integer. The second returns a `double`.

### `printf()` versus `return`

Consider these two functions:

```c
void display_sum(int a, int b)
{
    printf("%d\n", a + b);
}
```

And:

```c
int calculate_sum(int a, int b)
{
    return a + b;
}
```

The first displays the result. The second returns the result so another part of the program can use it.

For example:

```c
int total = calculate_sum(10, 20);
```

We can store the returned value, pass it to another function, or use it in another calculation. Separating calculation from presentation is important when designing larger applications.

## 7. Function declarations and definitions

So far, our examples have defined functions before `main()`. What happens if we define a function after `main()`?

The compiler needs to know the function's interface before it encounters a call to it. We provide that information using a **function declaration**, commonly called a function prototype.

```c
#include <stdio.h>

int calculate_sum(int a, int b);

int main(void)
{
    int result = calculate_sum(10, 20);

    printf("Result: %d\n", result);

    return 0;
}

int calculate_sum(int a, int b)
{
    return a + b;
}
```

The prototype is:

```c
int calculate_sum(int a, int b);
```

It declares the function's name, return type, and parameter types without providing its body.

### Declaration versus definition

| Concept | What it does |
|---|---|
| Declaration / prototype | Tells the compiler about the function interface |
| Definition | Provides the actual function implementation |
| Function call | Executes the function |

This distinction becomes particularly important when we separate programs into multiple source files on Day 19.

## 8. The `void` keyword

We have seen `void` in two different positions.

```c
void display_message(void)
{
    printf("Hello!\n");
}
```

Here:

- The first `void` means the function returns no value.
- The second `void` means the function accepts no parameters.

Compare these declarations:

| Declaration | Meaning |
|---|---|
| `void display_message(void);` | Accepts no arguments and returns no value |
| `int get_quantity(void);` | Accepts no arguments and returns an integer |
| `void display_quantity(int quantity);` | Accepts an integer and returns no value |
| `int calculate_quantity(int a, int b);` | Accepts two integers and returns an integer |

In C, explicitly writing `(void)` in a function declaration or definition means that the function accepts no parameters.

## 9. Variable scope and local variables

Consider:

```c
#include <stdio.h>

void display_message(void)
{
    int number = 10;

    printf("Number: %d\n", number);
}

int main(void)
{
    int value = 20;

    printf("Value: %d\n", value);

    display_message();

    return 0;
}
```

There are two local variables:

- `number` belongs to `display_message()`.
- `value` belongs to `main()`.

A local variable is accessible within the block where it is declared, subject to C's scope rules.

For example, `number` cannot be used directly inside `main()` because it was declared inside `display_message()`.

Scope helps us avoid unnecessary interference between different parts of a program. Two functions can use local variables with the same name without those variables becoming the same object.

We will explore storage duration and linkage later.

## 10. How C passes arguments to functions

This is an important concept: **C passes function arguments by value.**

That means the function receives a copy of the argument's value.

```c
#include <stdio.h>

void increase_number(int number)
{
    number++;
}

int main(void)
{
    int value = 10;

    increase_number(value);

    printf("%d\n", value);

    return 0;
}
```

Output:

```text
10
```

You might expect the output to be 11, but it remains 10.

Why? Because `increase_number()` receives a copy of `value`. The function changes its local parameter, not the original variable.

Later, on Day 11, we will study pointers. Pointers allow us to pass addresses so a function can operate on objects owned by its caller.

For now, remember: **C uses pass-by-value.**

## 11. Guided lab — Modular Inventory Processor

Now we will improve our Day 6 program. Previously, most of the logic was inside `main()`. This time, we will divide it into reusable functions.

### Requirements

The program must:

1. Validate the number of products.
2. Validate product quantities.
3. Classify stock levels.
4. Display an inventory summary.
5. Calculate the total quantity.
6. Use separate functions for these responsibilities.

### Complete program

Save this file as `inventory_functions.c`.

```c
#include <stdio.h>

/* Function declarations */
int is_valid_product_count(int count);

int is_valid_quantity(int quantity);

void display_stock_status(int quantity);

void display_inventory_summary(int product_count, long long total_quantity);


int main(void)
{
    int product_count;
    int quantity;
    long long total_quantity = 0;

    printf("=== INVENTORY MANAGEMENT SYSTEM ===\n");

    printf("Enter number of products: ");

    if (scanf("%d", &product_count) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    if (!is_valid_product_count(product_count))
    {
        printf("Product count must be between 1 and 100.\n");
        return 1;
    }

    for (int product = 1; product <= product_count; product++)
    {
        printf("\nEnter quantity for product %d: ", product);

        if (scanf("%d", &quantity) != 1)
        {
            printf("Invalid input.\n");
            return 1;
        }

        if (!is_valid_quantity(quantity))
        {
            printf("Invalid quantity. Enter a value between 0 and 1000000.\n");
            return 1;
        }

        total_quantity += quantity;

        printf("Product %d quantity: %d\n", product, quantity);

        display_stock_status(quantity);
    }

    display_inventory_summary(product_count, total_quantity);

    return 0;
}


/* Checks whether the product count is within the permitted range */
int is_valid_product_count(int count)
{
    return count >= 1 && count <= 100;
}


/* Checks whether a product quantity is valid */
int is_valid_quantity(int quantity)
{
    return quantity >= 0 && quantity <= 1000000;
}


/* Displays the stock classification */
void display_stock_status(int quantity)
{
    if (quantity == 0)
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
}


/* Displays the final inventory summary */
void display_inventory_summary(int product_count, long long total_quantity)
{
    printf("\n=== INVENTORY SUMMARY ===\n");

    printf("Products registered: %d\n", product_count);

    printf("Total units in inventory: %lld\n", total_quantity);
}
```

### Understanding the architecture

We now have four functions outside `main()`.

| Function | Responsibility | Return type |
|---|---|---|
| `is_valid_product_count()` | Validates product count | `int` |
| `is_valid_quantity()` | Validates quantity | `int` |
| `display_stock_status()` | Displays stock classification | `void` |
| `display_inventory_summary()` | Displays final summary | `void` |

Notice this expression:

```c
if (!is_valid_product_count(product_count))
```

The function returns an integer:

- `1` means valid.
- `0` means invalid.

The `!` operator reverses the result. Therefore, the `if` body executes when the product count is invalid.

### Example execution

```text
=== INVENTORY MANAGEMENT SYSTEM ===
Enter number of products: 3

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
gcc -std=c17 -Wall -Wextra -Wpedantic inventory_functions.c -o inventory_functions.exe
```

### Run in PowerShell

```powershell
.\inventory_functions.exe
```

### Engineering observation

Compare our Day 6 and Day 7 implementations:

- Day 6 organized the program around repeated execution.
- Day 7 organizes the program around responsibilities.

These are two different dimensions of program design:

- Loops control repetition.
- Functions organize behavior.

We will continue combining them as our application grows.

## 12. Independent exercises

Complete these exercises without copying the guided program.

1. **Greeting function:** Create a function named `display_greeting()` that prints a welcome message. Call it from `main()`.
2. **Addition function:** Create `int add(int a, int b)` that returns the sum of two integers.
3. **Maximum function:** Create `int find_max(int a, int b)` that returns the larger integer. If they are equal, return either value.
4. **Even-number checker:** Create `int is_even(int number)` that returns 1 when the number is even and 0 otherwise.
5. **Inventory value:** Create `double calculate_value(int quantity, double price)` that returns the total inventory value.
6. **Stock validation:** Create `int is_valid_stock(int quantity)` that accepts values from 0 to 1000 inclusive.
7. **Stock classification:** Create `void display_stock_status(int quantity)` that prints the correct stock classification.
8. **Modular inventory program:** Rebuild the Day 6 inventory processor using separate functions for validation, stock classification, and summary display.

### Additional challenge

Create a program with the following functions:

```c
int is_valid_product_count(int count);

int is_valid_quantity(int quantity);

int calculate_total(int previous_total, int quantity);

void display_stock_status(int quantity);

void display_summary(int product_count, int total_quantity);
```

Use these functions to process 10 products.

Do not use arrays yet. We will introduce them on Day 8.

## 13. Capstone connection

Today's work establishes the foundation for a modular Inventory Management System.

Instead of putting every operation inside `main()`, we can begin organizing the application into functions.

Eventually, we will have functions responsible for:

- Registering products.
- Validating product information.
- Updating inventory.
- Searching for products.
- Calculating totals.
- Reading and writing records.
- Displaying reports.

As the application grows, we will also separate function declarations and implementations into header and source files. That comes later in the curriculum.

## 14. Assessment checklist

Before considering Day 7 complete, you should be able to:

- [ ] Explain what a function is.
- [ ] Define and call a function.
- [ ] Explain the difference between parameters and arguments.
- [ ] Use functions with multiple parameters.
- [ ] Return values using `return`.
- [ ] Explain the difference between `void` and non-void functions.
- [ ] Write function prototypes.
- [ ] Explain the difference between declaration and definition.
- [ ] Explain local variable scope.
- [ ] Explain pass-by-value in C.
- [ ] Divide an application into smaller functions.
- [ ] Build and run the Modular Inventory Processor.
- [ ] Complete the independent exercises.

**Completion rule:** publishing the lesson does not automatically complete Day 7. Practical implementation, exercise review, and assessment are required.

## 15. Repository structure

```text
day-07/
├── README.md
├── examples/
│   └── inventory_functions.c
├── exercises/
│   └── README.md
└── project/
    └── README.md
```

---

## Lesson navigation

[← Day 6](../day-06/README.md) · [Day 8 →](../day-08/README.md)
