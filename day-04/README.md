# Day 4 — Input and Output in C

**Standard:** C17  
**Environment:** Windows, VS Code, GCC  
**Suggested time:** 3–4 hours  
**Capstone:** Inventory Management System

## 1. Learning objectives

By the end of this lesson, you should be able to:

- Explain input and output in a C program.
- Use `printf()` to display information.
- Use `scanf()` to receive information.
- Understand format specifiers.
- Read integers, floating-point numbers, and characters.
- Use the address-of operator `&` with `scanf()`.
- Check whether input was successfully read.
- Build an interactive product information program.

## 2. Understanding input and output

So far, our programs have mostly used values already written into the source code. For example:

```c
#include <stdio.h>

int main(void)
{
    int age = 25;

    printf("Age: %d\n", age);

    return 0;
}
```

The user cannot change the value while the program is running. The value is already assigned.

In an inventory application, a user should be able to enter a product ID, quantity, price, and category.

- **Input:** Information entering a program.
- **Output:** Information leaving a program, usually displayed to the user.

A typical flow is: user input → C program receives and processes information → program output.

## 3. Output using `printf()`

`printf()` is a function provided by the C standard library through the `stdio.h` header. Its purpose is to display formatted information.

```c
#include <stdio.h>

int main(void)
{
    printf("Welcome to the Inventory System!\n");

    return 0;
}
```

Output:

```text
Welcome to the Inventory System!
```

### Displaying variables

```c
#include <stdio.h>

int main(void)
{
    int quantity = 25;
    double price = 750.50;

    printf("Quantity: %d\n", quantity);
    printf("Price: %.2f\n", price);

    return 0;
}
```

Output:

```text
Quantity: 25
Price: 750.50
```

The special symbols `%d` and `%.2f` are format specifiers. They tell the formatted output function how to display the corresponding value.

## 4. Format specifiers

A format specifier tells a formatted input/output function what type of value it should process.

| Data type | `printf()` specifier | `scanf()` specifier |
|---|---|---|
| `int` | `%d` | `%d` |
| `float` | `%f` | `%f` |
| `double` | `%f` | `%lf` |
| `char` | `%c` | `%c` |
| String | `%s` | `%s` |

**Important distinction:**

- In `printf()`, a `float` argument is promoted to `double`, so `%f` is used for both `float` and `double`.
- In `scanf()`, `%f` expects a pointer to `float`, while `%lf` expects a pointer to `double`.

### Formatting decimal numbers

```c
double price = 750.5678;

printf("%f\n", price);
printf("%.2f\n", price);
printf("%.1f\n", price);
```

Output:

```text
750.567800
750.57
750.6
```

The number after the decimal point specifies how many digits are displayed after the decimal point.

## 5. Input using `scanf()`

`scanf()` receives formatted input from the standard input stream, normally the keyboard.

```c
#include <stdio.h>

int main(void)
{
    int age;

    printf("Enter your age: ");

    scanf("%d", &age);

    printf("Your age is %d\n", age);

    return 0;
}
```

Example interaction:

```text
Enter your age: 22
Your age is 22
```

What happened?

1. `int age;` declares a variable capable of storing an integer.
2. `printf()` displays a prompt.
3. `scanf("%d", &age);` reads an integer and stores it in `age`.
4. `printf()` displays the value received.

### What does `&` mean?

In `scanf("%d", &age);`, the `&` operator obtains the memory address of a variable. `scanf()` needs that address because it must know where to store the value it reads.

For now, remember:

- `age` represents the value stored in the variable.
- `&age` represents the memory address of that variable.

We will study pointers and memory addresses in greater depth on Days 11 and 13.

## 6. Receiving different data types

### Integer input

```c
int quantity;

printf("Enter product quantity: ");
scanf("%d", &quantity);
```

### Floating-point input

```c
double price;

printf("Enter product price: ");
scanf("%lf", &price);
```

Notice `%lf` because we are reading a `double`.

### Character input

```c
char category;

printf("Enter product category: ");
scanf(" %c", &category);
```

Notice the space before `%c`. That leading whitespace tells `scanf()` to skip whitespace characters, including a leftover newline, before reading the character.

Without it, character input can sometimes consume a newline left behind by an earlier input operation.

### String input

```c
char product_name[20];

printf("Enter product name: ");
scanf("%19s", product_name);
```

Here:

- `char` stores characters.
- `[20]` reserves space for 20 characters.
- `%19s` reads at most 19 characters, leaving room for the terminating null character.
- We do not use `&` with this character array because the array expression already provides an address suitable for this conversion.

For this beginner example, `%s` reads only one word. We will study strings and more flexible text input on Day 9.

## 7. Checking whether input succeeds

A reliable program should not blindly assume that the user always enters the correct type of information.

If an integer is expected but the user enters `twenty`, the conversion fails. We can check the return value of `scanf()`.

```c
#include <stdio.h>

int main(void)
{
    int quantity;

    printf("Enter quantity: ");

    if (scanf("%d", &quantity) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    printf("Quantity: %d\n", quantity);

    return 0;
}
```

The return value of `scanf()` is the number of successful assignments. Therefore, `scanf("%d", &quantity) != 1` means the expected integer was not successfully read.

We will study conditional statements in greater depth on Day 5. For now, understand why checking input matters.

## 8. Guided lab — Interactive product registration

Create a file named `product_registration.c`:

```c
#include <stdio.h>

int main(void)
{
    int product_id;
    int quantity;

    double price;

    char category;

    printf("=== PRODUCT REGISTRATION ===\n");

    printf("Enter product ID: ");

    if (scanf("%d", &product_id) != 1)
    {
        printf("Invalid product ID.\n");
        return 1;
    }

    printf("Enter product quantity: ");

    if (scanf("%d", &quantity) != 1)
    {
        printf("Invalid quantity.\n");
        return 1;
    }

    printf("Enter product price: ");

    if (scanf("%lf", &price) != 1)
    {
        printf("Invalid price.\n");
        return 1;
    }

    printf("Enter product category: ");

    if (scanf(" %c", &category) != 1)
    {
        printf("Invalid category.\n");
        return 1;
    }

    printf("\n=== PRODUCT DETAILS ===\n");

    printf("Product ID: %d\n", product_id);
    printf("Quantity: %d\n", quantity);
    printf("Price: %.2f\n", price);
    printf("Category: %c\n", category);

    return 0;
}
```

### Example interaction

```text
=== PRODUCT REGISTRATION ===
Enter product ID: 1001
Enter product quantity: 25
Enter product price: 750.50
Enter product category: E

=== PRODUCT DETAILS ===
Product ID: 1001
Quantity: 25
Price: 750.50
Category: E
```

### Compile and execute on Windows

Compile:

```powershell
gcc -std=c17 -Wall -Wextra -Wpedantic product_registration.c -o product_registration.exe
```

Run:

```powershell
.\product_registration.exe
```

Try entering different values. Also try entering text where an integer is expected and observe what happens.

## 9. Independent exercises

Complete these without copying the guided lab.

### Exercise 1 — Personal information

Write a program that asks the user for their age and displays it.

### Exercise 2 — Two numbers

Ask the user to enter two integers. Display both values and their sum.

### Exercise 3 — Product pricing

Ask the user to enter a product price using `double`. Display the price with two decimal places.

### Exercise 4 — Product registration

Ask the user for product ID, quantity, price, and category. Display all the entered information.

### Exercise 5 — Format specifiers

Write a program that declares one variable of each type: `int`, `float`, `double`, and `char`. Display each using the appropriate `printf()` format specifier.

### Exercise 6 — Input validation

Write a program that asks the user to enter an integer. Check the return value of `scanf()` and display an error message if the input is invalid.

### Exercise 7 — Inventory value

Ask the user for product quantity and price. Calculate and display:

`Inventory Value = Quantity × Price`

Display the result with two decimal places.

### Exercise 8 — Improve the registration program

Extend the guided lab to ask for the product's name using a bounded `%s` conversion. Display the name alongside the other information. This version accepts only a single-word product name.

## 10. Capstone connection

Day 4 changes an important aspect of our Inventory Management System.

Previously, values were hardcoded:

```c
int quantity = 25;
double price = 750.50;
```

Now, the application can receive information from its user:

```c
scanf("%d", &quantity);
scanf("%lf", &price);
```

This is an important transition: our application is becoming interactive.

As we progress, we will combine this with:

- Day 5: Conditional statements for validation and decisions.
- Day 6: Loops for repeated product entry.
- Day 7: Functions for reusable operations.
- Day 8: Arrays for storing multiple values.
- Day 10: Structures for representing complete products.

## 11. Assessment checklist

Before Day 4 can be marked complete, demonstrate that you can:

- [ ] Explain input and output.
- [ ] Use `printf()` to display information.
- [ ] Use `scanf()` to receive information.
- [ ] Select the correct format specifier.
- [ ] Explain the difference between `%f` and `%lf` in `scanf()`.
- [ ] Explain why `&` is used with ordinary variables in `scanf()`.
- [ ] Read an integer, a double, and a character.
- [ ] Check the return value of `scanf()`.
- [ ] Build the product registration program independently.
- [ ] Complete the independent exercises.

**Completion rule:** Publishing this lesson does not complete Day 4. Practical work, exercise review, and demonstrated understanding are still required.

---

## Lesson navigation

[← Day 3](../day-03/README.md) · [Day 5 →](../day-05/README.md)
