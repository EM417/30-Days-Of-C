# Day 12 — Searching, Sorting, and Algorithmic Thinking

## Learning objectives

By the end of this lesson, you should be able to:

1. Explain searching and sorting.
2. Implement linear search and binary search.
3. Implement bubble sort and selection sort.
4. Explain introductory Big-O notation.
5. Search and sort arrays of structures.
6. Accept and validate user input.
7. Build a menu-driven C application.
8. Combine functions, arrays, structures, pointers, and algorithms.

## 1. Why searching and sorting matter

Imagine an inventory contains hundreds of products. A user may want to find a product by ID, display products in ID order, or arrange products by price. Searching locates a record; sorting arranges records according to a defined rule.

## 2. Linear search

Linear search checks elements one at a time until it finds the target or reaches the end.

```c
int linear_search(const int array[], int size, int target)
{
    for (int i = 0; i < size; i++)
    {
        if (array[i] == target)
        {
            return i;
        }
    }

    return -1;
}
```

It works with sorted and unsorted data. Its worst-case time complexity is O(n). The function returns an index or -1 when the target is absent.

See [examples/linear_search.c](examples/linear_search.c).

## 3. Binary search

Binary search repeatedly divides a search range in half. Its essential requirement is that the data must already be sorted according to the same ordering used by the search.

```c
int binary_search(const int array[], int size, int target)
{
    int low = 0;
    int high = size - 1;

    while (low <= high)
    {
        int middle = low + (high - low) / 2;

        if (array[middle] == target)
        {
            return middle;
        }
        else if (target < array[middle])
        {
            high = middle - 1;
        }
        else
        {
            low = middle + 1;
        }
    }

    return -1;
}
```

Its worst-case time complexity is O(log n). The midpoint expression avoids the particular overflow risk of adding low and high directly.

See [examples/binary_search.c](examples/binary_search.c).

## 4. Sorting algorithms

Sorting rearranges values into a defined order, such as ascending or descending order.

### Bubble sort

Bubble sort repeatedly compares neighbouring elements and swaps them when they are in the wrong order. The largest remaining value moves toward the end on each pass.

The implementation in [examples/bubble_sort.c](examples/bubble_sort.c) uses a `swapped` flag to stop early if a pass makes no changes.

- Worst-case time: O(n²)
- Best-case time with the early-exit optimization: O(n)
- Extra space: O(1)

### Selection sort

Selection sort repeatedly finds the smallest element in the unsorted portion and places it at the beginning of that portion.

See [examples/selection_sort.c](examples/selection_sort.c).

- Best, average, and worst-case time: O(n²)
- Extra space: O(1)

## 5. Big-O notation

Big-O describes how an algorithm's resource requirements grow as the input size grows. Here we focus primarily on time complexity.

| Complexity | Name | General behaviour |
|---|---|---|
| O(1) | Constant | Does not grow with input size |
| O(log n) | Logarithmic | Grows slowly |
| O(n) | Linear | Grows proportionally |
| O(n log n) | Linearithmic | Common in efficient comparison sorting |
| O(n²) | Quadratic | Grows rapidly |

Examples:
- Accessing an array element by index: O(1).
- Linear search: O(n).
- Binary search: O(log n).
- Bubble sort and selection sort: O(n²) in the worst case.

Big-O is not an exact execution-time measurement. It describes growth, usually ignoring constant factors and lower-order terms.

## 6. Searching and sorting structures

Our inventory uses a structure:

```c
struct Product
{
    int id;
    char name[50];
    int quantity;
    double price;
};
```

When sorting products by ID or price, move the complete structure, not just the field being compared. Otherwise, a product's ID could become associated with another product's name, quantity, or price.

```c
struct Product temporary = products[i];
products[i] = products[j];
products[j] = temporary;
```

This preserves each record's fields as one logical unit.

## 7. User input and validation

An interactive application must not assume that every user enters valid information.

### Reading text

```c
char name[50];

printf("Enter product name: ");
if (fgets(name, sizeof(name), stdin) == NULL)
{
    /* Handle end of input. */
}
```

Unlike a basic `scanf("%s", name)`, `fgets` can accept spaces in a product name. Remember to handle the newline and the possibility that the input line is longer than the buffer.

### Converting numeric text

This lesson uses:
- `strtol()` to convert text to an integer.
- `strtod()` to convert text to a decimal number.

Validate that a conversion actually consumed input, that no unexpected characters remain, and that the value is within the permitted range. For prices, also reject non-finite values such as infinity and NaN.

The integrated example uses line-based input so that invalid input can be rejected and requested again.

## 8. Guided practical lab — Interactive Inventory Management System

Create `inventory_search_sort.c`. This application combines the algorithms with user input.

### Menu

1. Add product.
2. Display inventory.
3. Search using linear search.
4. Search using binary search.
5. Sort by product ID.
6. Sort by price.
7. Exit.

### Complete implementation

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <math.h>

#define MAX_PRODUCTS 100

struct Product
{
    int id;
    char name[50];
    int quantity;
    double price;
};

int read_line(const char *prompt, char buffer[], size_t size)
{
    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL)
    {
        return 0;
    }

    size_t length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\n')
    {
        buffer[length - 1] = '\0';
    }
    else if (!feof(stdin))
    {
        int character;

        while ((character = getchar()) != '\n' && character != EOF)
        {
            /* Discard the rest of the oversized input line. */
        }

        return -1;
    }

    return 1;
}

int read_integer(const char *prompt, int minimum, int maximum, int *value)
{
    char buffer[128];

    while (1)
    {
        int status = read_line(prompt, buffer, sizeof(buffer));

        if (status == 0)
        {
            return 0;
        }

        if (status == -1)
        {
            printf("Input is too long. Try again.\n");
            continue;
        }

        char *end;
        errno = 0;

        long result = strtol(buffer, &end, 10);

        while (isspace((unsigned char)*end))
        {
            end++;
        }

        if (end == buffer || *end != '\0' || errno == ERANGE ||
            result < minimum || result > maximum)
        {
            printf("Invalid number. Try again.\n");
            continue;
        }

        *value = (int)result;
        return 1;
    }
}

int read_price(const char *prompt, double *value)
{
    char buffer[128];

    while (1)
    {
        int status = read_line(prompt, buffer, sizeof(buffer));

        if (status == 0)
        {
            return 0;
        }

        if (status == -1)
        {
            printf("Input is too long. Try again.\n");
            continue;
        }

        char *end;
        errno = 0;

        double result = strtod(buffer, &end);

        while (isspace((unsigned char)*end))
        {
            end++;
        }

        if (end == buffer || *end != '\0' || errno == ERANGE ||
            !isfinite(result) || result < 0.0)
        {
            printf("Invalid price. Enter a valid nonnegative number.\n");
            continue;
        }

        *value = result;
        return 1;
    }
}

int linear_search(
    const struct Product products[],
    int count,
    int target_id
)
{
    for (int i = 0; i < count; i++)
    {
        if (products[i].id == target_id)
        {
            return i;
        }
    }

    return -1;
}

int binary_search(
    const struct Product products[],
    int count,
    int target_id
)
{
    int low = 0;
    int high = count - 1;

    while (low <= high)
    {
        int middle = low + (high - low) / 2;

        if (products[middle].id == target_id)
        {
            return middle;
        }
        else if (target_id < products[middle].id)
        {
            high = middle - 1;
        }
        else
        {
            low = middle + 1;
        }
    }

    return -1;
}

void bubble_sort_by_id(struct Product products[], int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        int swapped = 0;

        for (int j = 0; j < count - 1 - i; j++)
        {
            if (products[j].id > products[j + 1].id)
            {
                struct Product temporary = products[j];
                products[j] = products[j + 1];
                products[j + 1] = temporary;
                swapped = 1;
            }
        }

        if (!swapped)
        {
            break;
        }
    }
}

void selection_sort_by_price(struct Product products[], int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        int minimum_index = i;

        for (int j = i + 1; j < count; j++)
        {
            if (products[j].price < products[minimum_index].price)
            {
                minimum_index = j;
            }
        }

        struct Product temporary = products[i];
        products[i] = products[minimum_index];
        products[minimum_index] = temporary;
    }
}

void display_product(const struct Product *product)
{
    printf("\nProduct ID: %d\n", product->id);
    printf("Name: %s\n", product->name);
    printf("Quantity: %d\n", product->quantity);
    printf("Price: %.2f\n", product->price);
}

void display_inventory(const struct Product products[], int count)
{
    if (count == 0)
    {
        printf("\nInventory is empty.\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        printf("\n--------------------\n");
        display_product(&products[i]);
    }
}

int add_product(struct Product products[], int *count)
{
    if (*count >= MAX_PRODUCTS)
    {
        printf("Inventory capacity reached.\n");
        return 1;
    }

    struct Product new_product;

    if (!read_integer("Enter product ID: ", 1, INT_MAX, &new_product.id))
    {
        return 0;
    }

    if (linear_search(products, *count, new_product.id) != -1)
    {
        printf("A product with that ID already exists.\n");
        return 1;
    }

    while (1)
    {
        int status = read_line(
            "Enter product name: ",
            new_product.name,
            sizeof(new_product.name)
        );

        if (status == 0)
        {
            return 0;
        }

        if (status == -1)
        {
            printf("Product name is too long. Try again.\n");
            continue;
        }

        int has_non_whitespace = 0;

        for (size_t i = 0; new_product.name[i] != '\0'; i++)
        {
            if (!isspace((unsigned char)new_product.name[i]))
            {
                has_non_whitespace = 1;
                break;
            }
        }

        if (!has_non_whitespace)
        {
            printf("Product name cannot be empty.\n");
            continue;
        }

        break;
    }

    if (!read_integer(
        "Enter quantity: ",
        0,
        INT_MAX,
        &new_product.quantity
    ))
    {
        return 0;
    }

    if (!read_price("Enter price: ", &new_product.price))
    {
        return 0;
    }

    products[*count] = new_product;
    (*count)++;

    printf("\nProduct successfully registered.\n");

    return 1;
}

void display_menu(void)
{
    printf("\n=== INVENTORY MANAGEMENT SYSTEM ===\n");
    printf("1. Add product\n");
    printf("2. Display inventory\n");
    printf("3. Search using linear search\n");
    printf("4. Search using binary search\n");
    printf("5. Sort by product ID\n");
    printf("6. Sort by price\n");
    printf("7. Exit\n");
}

int main(void)
{
    struct Product products[MAX_PRODUCTS];
    int count = 0;
    int choice;

    while (1)
    {
        display_menu();

        if (!read_integer("Choose an option: ", 1, 7, &choice))
        {
            printf("\nInput ended. Exiting.\n");
            break;
        }

        if (choice == 1)
        {
            if (!add_product(products, &count))
            {
                printf("\nInput ended. Exiting.\n");
                break;
            }
        }
        else if (choice == 2)
        {
            display_inventory(products, count);
        }
        else if (choice == 3 || choice == 4)
        {
            int target_id;

            if (!read_integer(
                "Enter product ID to search: ",
                1,
                INT_MAX,
                &target_id
            ))
            {
                printf("\nInput ended. Exiting.\n");
                break;
            }

            int result;

            if (choice == 3)
            {
                result = linear_search(products, count, target_id);
            }
            else
            {
                bubble_sort_by_id(products, count);
                result = binary_search(products, count, target_id);
            }

            if (result != -1)
            {
                printf("\nProduct found.\n");
                display_product(&products[result]);
            }
            else
            {
                printf("\nProduct not found.\n");
            }
        }
        else if (choice == 5)
        {
            bubble_sort_by_id(products, count);
            printf("\nInventory sorted by product ID.\n");
        }
        else if (choice == 6)
        {
            selection_sort_by_price(products, count);
            printf("\nInventory sorted by price.\n");
        }
        else if (choice == 7)
        {
            printf("\nExiting inventory system.\n");
            break;
        }
    }

    return 0;
}
```

### Compile and run on Windows

```powershell
gcc -std=c17 -Wall -Wextra -Wpedantic inventory_search_sort.c -o inventory_search_sort.exe
.\inventory_search_sort.exe
```

The application has a fixed capacity of 100 products. Dynamic memory allocation is intentionally deferred to a later lesson.

### Example interaction

```text
=== INVENTORY MANAGEMENT SYSTEM ===
1. Add product
2. Display inventory
3. Search using linear search
4. Search using binary search
5. Sort by product ID
6. Sort by price
7. Exit

Choose an option: 1

Enter product ID: 1001
Enter product name: Gaming Laptop
Enter quantity: 15
Enter price: 750.50

Product successfully registered.

Choose an option: 1

Enter product ID: 1002
Enter product name: Wireless Mouse
Enter quantity: 40
Enter price: 18.75

Product successfully registered.

Choose an option: 4

Enter product ID to search: 1002

Product found.

Product ID: 1002
Name: Wireless Mouse
Quantity: 40
Price: 18.75
```

### What to observe

- Linear search works before sorting.
- Binary search sorts by ID before searching.
- Adding a new product can change the ordering, so the binary-search operation restores the required order.
- Sorting moves complete product structures.
- Input conversion and validation prevent invalid values from being accepted.
- The product name can contain spaces.
- Duplicate IDs are rejected.

## 9. Independent exercises

Complete these without copying the guided example.

1. Implement linear search for an integer array.
2. Search product structures by ID.
3. Implement binary search and test unsuccessful searches.
4. Implement bubble sort for product quantities.
5. Implement selection sort for product prices.
6. Sort complete product structures by ID.
7. Add a menu option to search by product name.
8. Add a menu option to sort by quantity.
9. Reject duplicate product IDs.
10. Count and compare the number of comparisons performed by the algorithms.

### Additional engineering challenges

- Implement descending-order sorting.
- Handle duplicate IDs and explain what the search function returns.
- Count comparisons for each sorting algorithm.
- Add a search by product name using `strcmp()`.

## 10. Project acceptance criteria

- [ ] Accept product details from the user.
- [ ] Validate IDs, quantities, and prices.
- [ ] Reject duplicate IDs.
- [ ] Display all stored products.
- [ ] Search using linear search.
- [ ] Search using binary search.
- [ ] Sort complete product records by ID.
- [ ] Sort complete product records by price.
- [ ] Handle invalid menu selections.
- [ ] Compile without warnings.
- [ ] Explain the algorithms and their complexity.

## 11. Connection to the Inventory Management System capstone

| Existing capability | Day 12 extension |
|---|---|
| Product structures | Search and sort complete product records |
| Arrays | Organize and traverse inventory records |
| Functions | Encapsulate each algorithm and menu operation |
| Pointers | Update the product count through a pointer |
| Strings | Accept names containing spaces |
| Input validation | Reject invalid user values |
| Algorithms | Locate and arrange records |

## 12. Phase II milestone

Day 12 concludes Phase II: Data Organization and Logic.

**Expected outcome:** a structured, interactive inventory application with reusable functions, organized records, user input validation, and basic search and sorting capabilities.

## Assessment checklist

- [ ] Explain the difference between searching and sorting.
- [ ] Implement linear search.
- [ ] Explain why binary search requires sorted data.
- [ ] Implement binary search.
- [ ] Implement bubble sort.
- [ ] Implement selection sort.
- [ ] Explain O(n), O(log n), and O(n²).
- [ ] Sort complete structures without corrupting records.
- [ ] Accept and validate user input.
- [ ] Build and test the interactive inventory application.

**Completion rule:** publishing this lesson is not completion. Day 12 is complete only after the learner implements the practical application, attempts the exercises, and demonstrates the expected competencies.

---

## Lesson navigation

[← Day 11](../day-11/README.md) · [Day 13 →](../day-13/README.md)
