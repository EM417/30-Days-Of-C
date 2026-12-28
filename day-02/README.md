# Day 2 — Variables, Constants and Data Types in C

**Standard:** C17  
**Environment:** Windows, VS Code, GCC  
**Suggested time:** 3–4 hours  
**Capstone:** Inventory Management System

## Learning objectives

By the end of this lesson, you should be able to:

- Explain what a variable represents in a C program.
- Declare, initialize, and assign values to variables.
- Identify the fundamental C data types and select an appropriate type for a value.
- Explain the purpose of constants and use `const`.
- Follow valid identifier naming rules.
- Use `sizeof` to inspect the storage size of a type or object.
- Use common `printf` format specifiers correctly.

## 1. What is a variable?

A variable is a named object whose stored value can be used by a program and, when permitted, changed while the program runs.

For example:

```c
int quantity = 15;
```

This statement creates an integer object named `quantity` and initializes it with the value `15`.

### Declaration

A declaration introduces the variable and specifies its type:

```c
int quantity;
```

### Initialization

Initialization gives an object its initial value when it is defined:

```c
int quantity = 15;
```

### Assignment

Assignment changes the value of an already declared, modifiable variable:

```c
int quantity;
quantity = 15;
quantity = 20;
```

The last assignment stores `20` in `quantity`.

**Important:** A local automatic variable that has not been initialized has an indeterminate value. Do not read it before assigning a valid value.

## 2. Fundamental data types

A data type determines what kind of value an object can represent and which operations are appropriate for it.

| Type | General purpose | Example |
|---|---|---|
| `int` | Integer values | `int quantity = 15;` |
| `char` | A character code unit | `char category = 'E';` |
| `float` | Floating-point values | `float weight = 2.5f;` |
| `double` | Floating-point values with greater minimum precision than `float` | `double price = 750.50;` |
| `void` | Represents the absence of a value; used in function and pointer contexts | `int main(void)` |

C also provides integer type variations such as `short`, `long`, `long long`, `signed`, and `unsigned`. We will examine these more deeply later.

A character literal uses single quotes:

```c
char grade = 'A';
```

A string literal uses double quotes:

```c
printf("Hello");
```

These are different kinds of values. A `char` is not a C string.

### Choosing a type

Think about the meaning and range of the value:

- Product quantity: `int`
- Product price in this introductory example: `double`
- Product category code: `char`
- A measured distance: possibly `float` or `double`, depending on required precision

Choose a type based on the requirements, not merely on which type looks familiar.

**Financial-data note:** Binary floating-point types cannot represent every decimal fraction exactly. Production financial software often represents money as integer minor units (such as cents) or uses an appropriate decimal arithmetic approach. We use `double` for this introductory exercise to focus on C variables and types.

## 3. Constants

A constant is a value that the program should not change through a particular object or name during normal execution.

Use `const` when defining an object that should not be modified through that identifier:

```c
const double tax_rate = 0.18;
```

An assignment such as `tax_rate = 0.20;` is not permitted because `tax_rate` is const-qualified.

C also has preprocessor macros:

```c
#define MAX_PRODUCTS 100
```

A macro is handled by the preprocessor. It is not a typed C object in the way a `const int` object is.

## 4. Naming variables

A variable name is an identifier. C identifiers are case-sensitive.

Examples of valid identifiers:

```c
int product_id;
int quantity;
double product_price;
```

Examples of invalid identifiers:

- `2quantity` — an identifier cannot begin with a digit.
- `product-price` — a hyphen is not permitted in an identifier.
- `float` — this is a reserved C keyword.

Use descriptive names. In this course, we will generally use `snake_case` for variables and functions.

## 5. Memory and sizeof

Variables are objects represented in memory. The `sizeof` operator reports the storage size, in bytes, of a type or object.

```c
printf("Size of int: %zu bytes\n", sizeof(int));
printf("Size of price: %zu bytes\n", sizeof(price));
```

The result of `sizeof` has type `size_t`, for which `%zu` is the appropriate `printf` conversion specifier in C17.

Do not assume every computer uses the same number of bytes for every C type. Exact sizes are implementation-dependent, subject to requirements imposed by the C standard. Your program should use `sizeof` when it needs to inspect the actual size on its target implementation.

## 6. Guided lab — Represent a product

Create a file named `variables.c`:

```c
#include <stdio.h>

int main(void)
{
    int product_id = 1001;
    int product_quantity = 15;

    double product_price = 750.50;

    char product_category = 'E';

    const int minimum_stock = 5;

    printf("Product ID: %d\n", product_id);
    printf("Product quantity: %d\n", product_quantity);
    printf("Product price: %.2f\n", product_price);
    printf("Product category: %c\n", product_category);
    printf("Minimum stock: %d\n", minimum_stock);

    return 0;
}
```

### Compile and run on Windows

Open the terminal in the directory containing the file.

Compile:

```powershell
gcc -std=c17 -Wall -Wextra -Wpedantic variables.c -o variables.exe
```

Run:

```powershell
.\variables.exe
```

### Understand the format specifiers

| Specifier | Used for in this example |
|---|---|
| `%d` | `int` |
| `%c` | `char` |
| `%f` | `double` passed to `printf` |
| `%.2f` | Floating-point output displayed to two digits after the decimal point |
| `%zu` | `size_t`, such as the result of `sizeof` |

Although `product_price` is a `double`, `%f` is correct for `printf`: a `float` argument is promoted to `double` in a variadic function call, and a `double` is passed as `double`.

### Experiment

1. Change the product quantity from `15` to `40`.
2. Change the product category from `'E'` to `'F'`.
3. Add a `sizeof` print statement for each variable.
4. Try assigning a new value to `minimum_stock`. Read the compiler diagnostic and explain why the assignment is rejected.

## 7. Independent exercises

Complete these without copying the guided lab.

### Exercise 1 — Explain the terms

In your own words, explain the difference between:

- Declaration
- Initialization
- Assignment

Give a short C example of each.

### Exercise 2 — Select appropriate types

Choose a suitable introductory C type for each value and explain your choice:

1. Number of students in a class.
2. A one-letter category code.
3. A person's body weight in kilograms.
4. A measured distance.
5. Number of registered users.

State any assumptions that affect your choice.

### Exercise 3 — Diagnose the error

Consider:

```c
const double tax_rate = 0.18;
tax_rate = 0.20;
```

Explain why this code is invalid and show a corrected version that uses a new const object if a second rate is required.

### Exercise 4 — Identifier validation

For each identifier below, state whether it is valid and explain why:

- `student_age`
- `2students`
- `student-name`
- `total_marks`
- `return`
- `productPrice`

### Exercise 5 — Student record

Write a program that declares and displays:

- A student ID.
- An age.
- A grade represented by a character.
- An average mark represented by a floating-point value.
- A const integer representing the maximum possible mark.

Use suitable format specifiers and compile with the warning flags from the lab.

### Exercise 6 — Inspect type sizes

Write a program that displays the result of `sizeof` for:

- `char`
- `short`
- `int`
- `long`
- `long long`
- `float`
- `double`

Use `%zu`. Record your output and explain why another computer or compiler may report different sizes.

## 8. Inventory Management System connection

Today, we represented one product using individual variables:

- `product_id`
- `product_quantity`
- `product_price`
- `product_category`
- `minimum_stock`

This is an intentionally simple first representation. As the project grows, we will need to organize multiple products and their related attributes. Arrays arrive on Day 8; structures arrive on Day 10; pointers and dynamic memory follow later.

The objective is to understand the data before introducing more complex ways to organize it.

## 9. Assessment checklist

Before considering Day 2 understood, you should be able to:

- [ ] Explain declaration, initialization, and assignment.
- [ ] Select a suitable type for a simple value.
- [ ] Distinguish a character literal from a string literal.
- [ ] Explain the role of `const`.
- [ ] Identify valid and invalid identifiers.
- [ ] Use `sizeof` and `%zu`.
- [ ] Compile and run the guided program with warnings enabled.
- [ ] Complete the independent exercises and explain your decisions.

**Completion rule:** Publishing this lesson does not complete Day 2. Practical work, exercise review, and demonstrated understanding are still required.

---

## Lesson navigation

[← Day 1](../day-01/README.md) · [Day 3 →](../day-03/README.md)
