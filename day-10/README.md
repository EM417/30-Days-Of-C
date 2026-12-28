# Day 10 — Structures, Enumerations and Unions in C

## Learning objectives

By the end of this lesson, you should be able to:

1. Explain why related values belong in a structure.
2. Declare, initialize, and access structure members.
3. Create and process arrays of structures.
4. Pass structures to functions by value and through pointers.
5. Define and use enumerated types.
6. Explain how unions differ from structures.
7. Use an enumeration to identify the active member of a tagged union.
8. Model inventory products as structured records.

## 1. Why structures?

So far, product information has been stored in separate arrays. For example:

```c
char product_names[100][50];
int quantities[100];
double prices[100];
```

The name, quantity, and price at index 4 describe the same product. This works, but the relationship is maintained by convention: every array must use the same index. A mistake can associate one product's name with another product's price.

A structure groups related fields into one record.

## 2. Declaring a structure

```c
struct Product
{
    int id;
    char name[50];
    int quantity;
    double price;
};
```

This defines a structure type named `struct Product`. It describes the fields each Product object contains; it does not itself create a product variable.

Create variables:

```c
struct Product laptop;
```

Initialize all members in declaration order:

```c
struct Product laptop = {1001, "Gaming Laptop", 15, 750.50};
```

Or use designated initializers, which make the field-to-value relationship explicit:

```c
struct Product laptop = {
    .id = 1001,
    .name = "Gaming Laptop",
    .quantity = 15,
    .price = 750.50
};
```

## 3. Accessing and changing members

Use the dot operator (`.`) with a structure variable.

```c
printf("%d\n", laptop.id);
printf("%s\n", laptop.name);
laptop.quantity = 20;
laptop.price = 725.00;
```

The expression `laptop.quantity` refers to the quantity member of that particular object.

## 4. Arrays of structures

A structure array stores multiple records of the same type.

```c
struct Product products[100];

products[0].id = 1001;
products[0].quantity = 15;
```

The first record is `products[0]`; its quantity is `products[0].quantity`.

A small example:

```c
#include <stdio.h>

struct Product
{
    int id;
    char name[50];
    int quantity;
};

int main(void)
{
    struct Product products[2] = {
        {1001, "Keyboard", 12},
        {1002, "Mouse", 25}
    };

    for (int i = 0; i < 2; i++)
    {
        printf("%d | %s | %d\n",
               products[i].id,
               products[i].name,
               products[i].quantity);
    }

    return 0;
}
```

## 5. Passing structures to functions

### Pass by value

```c
void display_product(struct Product product)
{
    printf("%s: %d units\n", product.name, product.quantity);
}
```

The function receives a copy of the structure. Changes to that parameter do not change the caller's original structure. Copying a structure copies its members; a character array member is copied as part of the structure.

### Pass through a pointer

```c
void update_quantity(struct Product *product)
{
    product->quantity = 50;
}
```

The parameter is a pointer to the original structure. The arrow operator (`->`) accesses a member through a structure pointer. This:

```c
product->quantity
```

is equivalent to:

```c
(*product).quantity
```

Pointers are the focus of Day 11. For now, understand the distinction: a structure parameter copies a record; a pointer parameter can refer to the caller's record.

## 6. Enumerations

An enumeration defines a set of named integer constants.

```c
enum ProductCategory
{
    ELECTRONICS,
    CLOTHING,
    FURNITURE,
    FOOD
};
```

By default, the first enumerator has value 0 and subsequent enumerators increase by one. You can assign explicit values:

```c
enum ProductCategory
{
    ELECTRONICS = 1,
    CLOTHING,
    FURNITURE,
    FOOD
};
```

Now the values are 1, 2, 3, and 4.

Use an enum as a structure member:

```c
struct Product
{
    int id;
    char name[50];
    int quantity;
    double price;
    enum ProductCategory category;
};
```

Enums improve readability compared with unexplained numeric codes. C does not automatically prevent an enum object from holding an integer value that is not one of its named enumerators, so validate external input before converting it.

## 7. Unions

A structure allocates storage for all its members. A union provides shared storage: its members overlap.

```c
union Measurement
{
    int whole_number;
    float decimal_number;
    char symbol;
};
```

A union is useful when a value can be one of several alternative types, but only one alternative is active at a time.

```c
union Measurement measurement;
measurement.whole_number = 42;
printf("%d\n", measurement.whole_number);

measurement.decimal_number = 3.5f;
printf("%.1f\n", measurement.decimal_number);
```

After assigning the decimal member, do not expect the previous integer value to remain available. The members share storage. The size of a union is sufficient for its largest member and may include padding.

### Tagged unions

A tagged union combines a union with a separate discriminator that records which member is active.

```c
enum ValueType
{
    INTEGER_VALUE,
    DECIMAL_VALUE
};

union NumericValue
{
    int integer;
    double decimal;
};

struct TaggedValue
{
    enum ValueType type;
    union NumericValue value;
};
```

The `type` field tells the program which union member to read. The program must maintain this invariant: when `type` is `INTEGER_VALUE`, use `value.integer`; when it is `DECIMAL_VALUE`, use `value.decimal`.

## 8. Guided lab — structured inventory

The lab below replaces separate product arrays with an array of `struct Product` records. It accepts products, validates basic input, displays the records, calculates total inventory value, and searches by product ID.

Create `structured_inventory.c`:

```c
#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50

enum ProductCategory
{
    ELECTRONICS = 1,
    CLOTHING,
    FURNITURE,
    FOOD
};

struct Product
{
    int id;
    char name[MAX_NAME_LENGTH];
    int quantity;
    double price;
    enum ProductCategory category;
};

int read_line(char buffer[], size_t capacity)
{
    if (fgets(buffer, (int)capacity, stdin) == NULL)
    {
        return 0;
    }

    size_t length = strcspn(buffer, "\n");

    if (buffer[length] == '\n')
    {
        buffer[length] = '\0';
    }
    else
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            /* Discard the rest of an overlong line. */
        }

        if (length == capacity - 1)
        {
            return 0;
        }
    }

    if (buffer[0] == '\0')
    {
        return 0;
    }

    return 1;
}

void discard_input_line(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* Discard remaining characters. */
    }
}

int read_category(enum ProductCategory *category)
{
    int choice;

    printf("Category (1 Electronics, 2 Clothing, 3 Furniture, 4 Food): ");

    if (scanf("%d", &choice) != 1)
    {
        return 0;
    }

    discard_input_line();

    if (choice < ELECTRONICS || choice > FOOD)
    {
        return 0;
    }

    *category = (enum ProductCategory)choice;
    return 1;
}

void display_products(const struct Product products[], int count)
{
    printf("\n--- INVENTORY ---\n");

    for (int i = 0; i < count; i++)
    {
        printf("ID: %d | Name: %s | Quantity: %d | Price: %.2f | Category: %d\n",
               products[i].id,
               products[i].name,
               products[i].quantity,
               products[i].price,
               products[i].category);
    }
}

double calculate_inventory_value(const struct Product products[], int count)
{
    double total = 0.0;

    for (int i = 0; i < count; i++)
    {
        total += products[i].quantity * products[i].price;
    }

    return total;
}

int find_product_by_id(const struct Product products[], int count, int target_id)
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

int main(void)
{
    struct Product products[MAX_PRODUCTS];
    int count;

    printf("How many products do you want to register? ");

    if (scanf("%d", &count) != 1)
    {
        printf("Invalid product count.\n");
        return 1;
    }

    discard_input_line();

    if (count < 1 || count > MAX_PRODUCTS)
    {
        printf("Product count must be between 1 and %d.\n", MAX_PRODUCTS);
        return 1;
    }

    for (int i = 0; i < count; i++)
    {
        printf("\nProduct %d\n", i + 1);

        printf("ID: ");
        if (scanf("%d", &products[i].id) != 1 || products[i].id <= 0)
        {
            printf("Invalid product ID.\n");
            return 1;
        }
        discard_input_line();

        printf("Name: ");
        if (!read_line(products[i].name, sizeof products[i].name))
        {
            printf("Invalid or overlong product name.\n");
            return 1;
        }

        printf("Quantity: ");
        if (scanf("%d", &products[i].quantity) != 1 ||
            products[i].quantity < 0)
        {
            printf("Invalid quantity.\n");
            return 1;
        }
        discard_input_line();

        printf("Price: ");
        if (scanf("%lf", &products[i].price) != 1 ||
            products[i].price < 0.0)
        {
            printf("Invalid price.\n");
            return 1;
        }
        discard_input_line();

        if (!read_category(&products[i].category))
        {
            printf("Invalid category.\n");
            return 1;
        }
    }

    display_products(products, count);

    printf("\nTotal inventory value: %.2f\n",
           calculate_inventory_value(products, count));

    int target_id;

    printf("\nEnter a product ID to search: ");
    if (scanf("%d", &target_id) != 1)
    {
        printf("Invalid search ID.\n");
        return 1;
    }

    int index = find_product_by_id(products, count, target_id);

    if (index == -1)
    {
        printf("Product not found.\n");
    }
    else
    {
        printf("Found: %s, quantity: %d\n",
               products[index].name,
               products[index].quantity);
    }

    return 0;
}
```

Compile with GCC in the terminal:

```powershell
gcc -std=c17 -Wall -Wextra -Wpedantic structured_inventory.c -o structured_inventory.exe
.\structured_inventory.exe
```

The lab intentionally leaves some production concerns for later: it does not detect duplicate IDs, and it uses `double` for a simple introductory money calculation. We will improve validation, data representation, and persistence in later days.

## 9. Independent exercises

Complete these without copying the guided lab line by line.

1. Define a `struct Student` with an ID, name, and score. Create and display one student.
2. Define a `struct Product` with ID, name, quantity, and price. Initialize it using designated initializers.
3. Change the quantity of an existing product and print the updated record.
4. Create an array of five products and display all five using a loop.
5. Write a function that receives a product by value and displays it.
6. Write a function that receives a product pointer and updates its quantity. Explain why the caller's object changes.
7. Define an enum for four order statuses and print a readable label for each status.
8. Create a union that can store an integer or a floating-point value. Demonstrate that its members share storage.
9. Create a tagged union for integer and decimal values. Write code that checks the tag before reading the corresponding member.
10. Extend the inventory lab to count products in a selected category.

### Additional challenges

- Reject duplicate product IDs.
- Count how many products have zero stock.
- Find the most expensive product.
- Find the product with the highest quantity.
- Update a product's quantity using its ID.

## 10. Connection to the capstone

| Before Day 10 | After Day 10 |
|---|---|
| Product attributes spread across separate arrays | One `struct Product` record groups related fields |
| Numeric category codes without names | `enum ProductCategory` gives category values meaning |
| Functions coordinate parallel arrays | Functions accept product records and arrays of records |
| No explicit model for alternative value types | Unions and tagged unions introduce shared-storage alternatives |

The capstone's product record will evolve as we add memory management, file persistence, modular design, and testing.

## Assessment checklist

You should be able to explain and demonstrate:

- [ ] What a structure type describes and how to create a structure variable.
- [ ] How to initialize and access structure members.
- [ ] How an array of structures is traversed.
- [ ] The difference between passing a structure by value and passing a pointer.
- [ ] What an enumeration represents and why input values must be validated.
- [ ] How a union's storage differs from a structure's storage.
- [ ] Why a tagged union needs a discriminator.
- [ ] A working structured inventory program compiled with warning flags.

**Completion rule:** publishing this lesson is not completion. We will mark Day 10 complete only after you implement the lab, attempt the exercises, and demonstrate the expected competencies.

---

## Lesson navigation

[← Day 9](../day-09/README.md) · [Day 11 →](../day-11/README.md)
