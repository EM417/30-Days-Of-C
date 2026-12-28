# Day 8 — Arrays in C

## 1. Learning objectives

By the end of this lesson, you should be able to:

1. Explain what an array is and why it is useful.
2. Declare and initialize arrays.
3. Access and modify array elements using indexes.
4. Traverse arrays using loops.
5. Calculate the number of elements in an array.
6. Perform basic operations on arrays.
7. Pass arrays to functions.
8. Apply arrays to our Inventory Management System.

## 2. The problem arrays solve

Imagine that our inventory system has five products. We want to store their quantities:

\`\`\`c
int product_1_quantity = 10;
int product_2_quantity = 25;
int product_3_quantity = 8;
int product_4_quantity = 40;
int product_5_quantity = 15;
\`\`\`

This works, but imagine managing 100 products. We would need 100 separate variables.

Instead, C provides **arrays**.

An array allows us to store multiple elements of the same data type under one variable name.

\`\`\`c
int quantities[5] = {10, 25, 8, 40, 15};
\`\`\`

One variable now represents five integer values.

| Index | 0 | 1 | 2 | 3 | 4 |
|---|---:|---:|---:|---:|---:|
| Value | 10 | 25 | 8 | 40 | 15 |

Each element has an index, beginning at zero.

## 3. Declaring an array

The general syntax is:

\`\`\`c
data_type array_name[array_size];
\`\`\`

For example:

\`\`\`c
int quantities[5];
\`\`\`

| Component | Meaning |
|---|---|
| \`int\` | Data type of each element |
| \`quantities\` | Array name |
| \`[5]\` | Number of elements |

This declaration creates an array capable of holding five integers.

Other examples:

\`\`\`c
double prices[10];

char categories[5];

float measurements[20];
\`\`\`

All elements in an ordinary C array have the same declared type.

## 4. Initializing an array

We can assign initial values when declaring an array.

\`\`\`c
int quantities[5] = {10, 25, 8, 40, 15};
\`\`\`

We can also let the compiler determine the number of elements:

\`\`\`c
int quantities[] = {10, 25, 8, 40, 15};
\`\`\`

Here, the compiler determines that the array contains five elements.

### Partial initialization

Consider:

\`\`\`c
int quantities[5] = {10, 25};
\`\`\`

The resulting values are:

\`\`\`text
10, 25, 0, 0, 0
\`\`\`

The remaining elements are initialized to zero.

This is different from declaring an uninitialized local array:

\`\`\`c
int quantities[5];
\`\`\`

Its elements have indeterminate values until you initialize or assign them. Do not assume that an uninitialized local array contains zeros.

## 5. Understanding array indexes

C arrays use zero-based indexing. The first element is at index \`0\`, not index \`1\`.

For an array containing five elements:

| Element position | Index |
|---|---:|
| First | 0 |
| Second | 1 |
| Third | 2 |
| Fourth | 3 |
| Fifth | 4 |

We access elements using square brackets.

\`\`\`c
#include <stdio.h>

int main(void)
{
    int quantities[5] = {10, 25, 8, 40, 15};

    printf("%d\\n", quantities[0]);
    printf("%d\\n", quantities[1]);
    printf("%d\\n", quantities[2]);

    return 0;
}
\`\`\`

Output:

\`\`\`text
10
25
8
\`\`\`

### Modifying an element

We can change an individual element:

\`\`\`c
quantities[2] = 30;
\`\`\`

The third element changes from \`8\` to \`30\`.

The updated array is:

\`\`\`text
10, 25, 30, 40, 15
\`\`\`

### Critical rule: array bounds

For an array containing five elements:

\`\`\`c
int quantities[5];
\`\`\`

Valid indexes are \`0, 1, 2, 3, 4\`.

This is invalid:

\`\`\`c
quantities[5] = 100;
\`\`\`

Index \`5\` is outside the array. C does not automatically check array boundaries. Accessing an element outside the array's valid range causes undefined behavior.

**Engineering rule:** always ensure that an array index is between zero and the number of elements minus one.

## 6. Traversing arrays with loops

We now combine Day 6 (loops) with Day 8 (arrays).

Suppose we want to display every product quantity. Instead of writing a separate statement for every element, use a loop:

\`\`\`c
#include <stdio.h>

int main(void)
{
    int quantities[5] = {10, 25, 8, 40, 15};

    for (int i = 0; i < 5; i++)
    {
        printf("Product %d quantity: %d\\n", i + 1, quantities[i]);
    }

    return 0;
}
\`\`\`

Output:

\`\`\`text
Product 1 quantity: 10
Product 2 quantity: 25
Product 3 quantity: 8
Product 4 quantity: 40
Product 5 quantity: 15
\`\`\`

Examine the loop:

\`\`\`c
for (int i = 0; i < 5; i++)
\`\`\`

- \`int i = 0\`: begin at the first index.
- \`i < 5\`: continue while the index is less than five.
- \`i++\`: move to the next index.

The expression \`quantities[i]\` accesses the element at the current index.

This is called **array traversal**.

## 7. Finding the number of array elements

C provides the \`sizeof\` operator. Remember from Day 2 that \`sizeof\` returns the size of an object in bytes.

\`\`\`c
#include <stdio.h>

int main(void)
{
    int quantities[5] = {10, 25, 8, 40, 15};

    size_t total_elements = sizeof(quantities) / sizeof(quantities[0]);

    for (size_t i = 0; i < total_elements; i++)
    {
        printf("%d\\n", quantities[i]);
    }

    return 0;
}
\`\`\`

Why does this work?

- \`sizeof(quantities)\` gives the total size of the array in bytes.
- \`sizeof(quantities[0])\` gives the size of one element in bytes.
- Dividing the total by the size of one element gives the number of elements.

Here, \`size_t\` is an unsigned integer type commonly used to represent sizes and array indexes. The \`stdio.h\` header makes \`size_t\` available in this example.

**Important limitation:** this technique works where the array itself is available as an array object. When an array is passed to a function, the parameter behaves as a pointer, and \`sizeof\` on that parameter does not give the original array's length. We will handle that explicitly in this lesson.

## 8. Performing calculations with arrays

Arrays are useful when we need to process collections of data. For example, we can calculate the total quantity of all products.

\`\`\`c
#include <stdio.h>

int main(void)
{
    int quantities[5] = {10, 25, 8, 40, 15};

    int total = 0;

    for (int i = 0; i < 5; i++)
    {
        total += quantities[i];
    }

    printf("Total inventory: %d\\n", total);

    return 0;
}
\`\`\`

Output:

\`\`\`text
Total inventory: 98
\`\`\`

The key instruction is:

\`\`\`c
total += quantities[i];
\`\`\`

Each element is added to the accumulator.

We can also calculate the average:

\`\`\`c
double average = (double) total / 5;

printf("Average quantity: %.2f\\n", average);
\`\`\`

The cast to \`double\` ensures that the division is performed using floating-point arithmetic.

## 9. Passing arrays to functions

Now we combine Day 7 and Day 8.

We can pass an array to a function:

\`\`\`c
#include <stdio.h>

void display_quantities(int quantities[], int size);

int main(void)
{
    int quantities[5] = {10, 25, 8, 40, 15};

    display_quantities(quantities, 5);

    return 0;
}

void display_quantities(int quantities[], int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%d\\n", quantities[i]);
    }
}
\`\`\`

The function receives:

1. The array's elements through the array parameter.
2. The number of elements through \`size\`.

### Why do we pass the size separately?

In a function parameter, an array declaration such as:

\`\`\`c
int quantities[]
\`\`\`

is adjusted to a pointer parameter. The function does not automatically receive the original array's length.

That is why we pass the size separately:

\`\`\`c
display_quantities(quantities, 5);
\`\`\`

This is a fundamental C programming pattern. We will study the relationship between arrays and pointers more deeply on Day 11.

## 10. Guided lab — Inventory Quantity Manager

Now we will build a more capable inventory processor.

### Requirements

The program must:

1. Store quantities for multiple products in an array.
2. Ask the user how many products they want to register.
3. Accept each product's quantity.
4. Display all registered quantities.
5. Calculate the total inventory.
6. Calculate the average quantity.
7. Identify the highest quantity.

### Complete program

Save this file as \`inventory_arrays.c\`.

\`\`\`c
#include <stdio.h>

#define MAX_PRODUCTS 100

void display_quantities(int quantities[], int size);

long long calculate_total(int quantities[], int size);

double calculate_average(int quantities[], int size);

int find_highest_quantity(int quantities[], int size);


int main(void)
{
    int quantities[MAX_PRODUCTS];

    int product_count;

    printf("=== INVENTORY QUANTITY MANAGER ===\\n");

    printf("Enter number of products (1-100): ");

    if (scanf("%d", &product_count) != 1)
    {
        printf("Invalid input.\\n");
        return 1;
    }

    if (product_count < 1 || product_count > MAX_PRODUCTS)
    {
        printf("Invalid product count.\\n");
        return 1;
    }

    for (int i = 0; i < product_count; i++)
    {
        printf("Enter quantity for product %d: ", i + 1);

        if (scanf("%d", &quantities[i]) != 1)
        {
            printf("Invalid input.\\n");
            return 1;
        }

        if (quantities[i] < 0 || quantities[i] > 1000000)
        {
            printf("Invalid quantity.\\n");
            return 1;
        }
    }

    printf("\\n=== REGISTERED QUANTITIES ===\\n");

    display_quantities(quantities, product_count);

    printf("\\nTotal inventory: %lld\\n",
           calculate_total(quantities, product_count));

    printf("Average quantity: %.2f\\n",
           calculate_average(quantities, product_count));

    printf("Highest quantity: %d\\n",
           find_highest_quantity(quantities, product_count));

    return 0;
}


void display_quantities(int quantities[], int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("Product %d: %d\\n", i + 1, quantities[i]);
    }
}


long long calculate_total(int quantities[], int size)
{
    long long total = 0;

    for (int i = 0; i < size; i++)
    {
        total += quantities[i];
    }

    return total;
}


double calculate_average(int quantities[], int size)
{
    long long total = calculate_total(quantities, size);

    return (double) total / size;
}


int find_highest_quantity(int quantities[], int size)
{
    int highest = quantities[0];

    for (int i = 1; i < size; i++)
    {
        if (quantities[i] > highest)
        {
            highest = quantities[i];
        }
    }

    return highest;
}
\`\`\`

### Example execution

\`\`\`text
=== INVENTORY QUANTITY MANAGER ===
Enter number of products (1-100): 4

Enter quantity for product 1: 10
Enter quantity for product 2: 25
Enter quantity for product 3: 8
Enter quantity for product 4: 40

=== REGISTERED QUANTITIES ===
Product 1: 10
Product 2: 25
Product 3: 8
Product 4: 40

Total inventory: 83
Average quantity: 20.75
Highest quantity: 40
\`\`\`

### Compile

\`\`\`powershell
gcc -std=c17 -Wall -Wextra -Wpedantic inventory_arrays.c -o inventory_arrays.exe
\`\`\`

Run:

\`\`\`powershell
.\\inventory_arrays.exe
\`\`\`

## 11. Understanding the program's architecture

Our program now has four separate functions.

| Function | Responsibility |
|---|---|
| \`display_quantities()\` | Displays all array elements |
| \`calculate_total()\` | Calculates the total quantity |
| \`calculate_average()\` | Calculates the average |
| \`find_highest_quantity()\` | Finds the largest quantity |

Notice the relationship between arrays and functions:

- Arrays organize collections of data.
- Functions organize operations on that data.

This combination is central to building larger applications in C.

## 12. Independent exercises

Complete these without copying the guided lab.

1. **Array declaration:** Create an integer array containing the quantities of six products.
2. **Array modification:** Change the third element and display the updated array.
3. **Array traversal:** Use a \`for\` loop to display every element.
4. **Total calculation:** Write a program that calculates the sum of all elements.
5. **Average calculation:** Calculate the average of an array of ten integers.
6. **Maximum and minimum:** Find both the highest and lowest values in an array.
7. **Array function:** Create a function that receives an integer array and its size, then displays all elements.
8. **Inventory analysis:** Create a program that stores product quantities and reports the total, average, highest quantity, and lowest quantity.

### Additional challenge

Build an inventory analysis program that:

- Accepts up to 100 products.
- Stores their quantities in an array.
- Counts how many products have zero stock.
- Counts how many have fewer than five units.
- Calculates the total inventory.
- Identifies the product index with the highest quantity.

Do not use structures yet. We will introduce structures on Day 10.

## 13. Capstone connection

Our Inventory Management System is becoming more capable.

Previously, we processed product quantities individually. Now, we can store multiple quantities in an array and process them systematically.

This will become useful for:

- Managing collections of product quantities.
- Calculating inventory statistics.
- Identifying low-stock products.
- Searching product records.
- Sorting product information.

On Day 9, we will introduce strings and character manipulation. On Day 10, structures will let us group related product attributes into a single record.

## 14. Assessment checklist

Before considering Day 8 complete, you should be able to:

- [ ] Explain what an array is.
- [ ] Declare and initialize arrays.
- [ ] Explain zero-based indexing.
- [ ] Access and modify array elements.
- [ ] Explain array bounds and invalid indexes.
- [ ] Traverse arrays using loops.
- [ ] Calculate array length using \`sizeof\` where appropriate.
- [ ] Calculate totals and averages.
- [ ] Pass arrays to functions.
- [ ] Explain why array length is passed separately to functions.
- [ ] Build and run the Inventory Quantity Manager.
- [ ] Complete the independent exercises.

**Completion rule:** publishing the lesson does not automatically complete Day 8. Practical implementation, exercise review, and assessment are required.

## 15. Repository structure

\`\`\`text
day-08/
├── README.md
├── examples/
│   └── inventory_arrays.c
├── exercises/
│   └── README.md
└── project/
    └── README.md
\`\`\`

---

## Lesson navigation

[← Day 7](../day-07/README.md) · [Day 9 →](../day-09/README.md)
