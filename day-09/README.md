# Day 9 — Strings and Character Manipulation in C

## 1. Learning objectives

By the end of this lesson, you should be able to:

1. Distinguish a character from a string.
2. Explain how C represents strings.
3. Declare and initialize character arrays.
4. Read strings containing spaces.
5. Display strings using \`printf\`.
6. Use common functions from \`string.h\`.
7. Compare, copy, and measure strings.
8. Manipulate individual characters using \`ctype.h\`.
9. Pass strings to functions.
10. Add product names and text-based search to our inventory application.

## 2. Understanding characters and strings

A character represents one character:

\`\`\`c
char category = 'E';
\`\`\`

A string represents a sequence of characters:

\`\`\`c
char product_name[] = "Laptop";
\`\`\`

C does not have a dedicated built-in string data type. Instead, it represents strings using arrays of characters.

| Character | String |
|---|---|
| \`char category = 'E';\` | \`char name[] = "Laptop";\` |
| Uses single quotes | Uses double quotes |
| Stores one character | Stores multiple characters |

## 3. How C stores strings

Consider:

\`\`\`c
char name[] = "CAT";
\`\`\`

C stores the string as four characters:

| Index | 0 | 1 | 2 | 3 |
|---|---|---|---|---|
| Stored character | C | A | T | \`\\0\` |

The null terminator, \`'\\0'\`, marks the end of a C string.

The array contains four characters, even though the visible text has only three.

This declaration:

\`\`\`c
char name[] = "CAT";
\`\`\`

is effectively equivalent to:

\`\`\`c
char name[] = {'C', 'A', 'T', '\\0'};
\`\`\`

A character array is not automatically a valid string. It must contain a null terminator within its allocated storage before string functions can safely process it.

## 4. Declaring and initializing strings

We can declare a character array with a fixed capacity:

\`\`\`c
char product_name[50];
\`\`\`

This array can hold at most 49 visible characters plus the null terminator.

We can initialize it immediately:

\`\`\`c
char product_name[50] = "Laptop";
\`\`\`

Or let the compiler determine its size:

\`\`\`c
char product_name[] = "Laptop";
\`\`\`

The last declaration allocates enough space for the six visible characters plus the terminator.

### Modifying individual characters

Because strings are character arrays, we can access individual characters using indexes.

\`\`\`c
char product_name[] = "Laptop";

product_name[0] = 'l';

printf("%s\\n", product_name);
\`\`\`

Output:

\`\`\`text
laptop
\`\`\`

## 5. Reading strings from users

You already learned \`scanf()\` on Day 4.

\`\`\`c
char product_name[50];

scanf("%s", product_name);
\`\`\`

If the user enters \`Gaming Laptop\`, \`scanf("%s", ...)\` reads only the first word: \`Gaming\`.

### Introducing \`fgets()\`

The \`fgets()\` function reads a line of text, including spaces.

\`\`\`c
#include <stdio.h>

int main(void)
{
    char product_name[50];

    printf("Enter product name: ");

    if (fgets(product_name, sizeof(product_name), stdin) == NULL)
    {
        printf("Could not read product name.\\n");
        return 1;
    }

    printf("Product name: %s", product_name);

    return 0;
}
\`\`\`

Understand the arguments:

| Argument | Meaning |
|---|---|
| \`product_name\` | Destination character array |
| \`sizeof(product_name)\` | Maximum number of bytes to read |
| \`stdin\` | Standard input, usually the keyboard |

\`fgets()\` reads at most one less than the supplied capacity and adds a null terminator when it successfully reads input. It can also retain the newline character.

### Removing the newline

The \`string.h\` library provides \`strcspn()\`:

\`\`\`c
#include <stdio.h>
#include <string.h>

int main(void)
{
    char product_name[50];

    printf("Enter product name: ");

    if (fgets(product_name, sizeof(product_name), stdin) == NULL)
    {
        return 1;
    }

    product_name[strcspn(product_name, "\\n")] = '\\0';

    printf("Product name: %s\\n", product_name);

    return 0;
}
\`\`\`

This finds the first newline, if present, and replaces it with the null terminator.

## 6. The \`string.h\` library

C provides functions for working with strings through:

\`\`\`c
#include <string.h>
\`\`\`

### A. \`strlen()\` — measuring string length

\`\`\`c
char name[] = "Laptop";

printf("%zu\\n", strlen(name));
\`\`\`

Output:

\`\`\`text
6
\`\`\`

\`strlen()\` counts visible characters before the null terminator. It does not count the terminator itself. Its return type is \`size_t\`, which is why the example uses \`%zu\`.

### B. \`strcmp()\` — comparing strings

You cannot compare two strings using \`==\` to check whether their contents match. Use \`strcmp()\`:

\`\`\`c
#include <stdio.h>
#include <string.h>

int main(void)
{
    char first[] = "Laptop";
    char second[] = "Laptop";

    if (strcmp(first, second) == 0)
    {
        printf("Names match.\\n");
    }
    else
    {
        printf("Names do not match.\\n");
    }

    return 0;
}
\`\`\`

\`strcmp()\` returns zero when the strings are equal, a negative value when the first string compares less than the second, and a positive value when it compares greater.

The comparison is case-sensitive. \`"Laptop"\` and \`"laptop"\` are different strings.

### C. \`strcpy()\` — copying strings

\`\`\`c
#include <stdio.h>
#include <string.h>

int main(void)
{
    char source[] = "Laptop";
    char destination[50];

    strcpy(destination, source);

    printf("%s\\n", destination);

    return 0;
}
\`\`\`

The destination must have enough capacity for the source string and its null terminator. \`strcpy()\` does not check the destination's capacity.

### D. \`strcat()\` — joining strings

\`\`\`c
#include <stdio.h>
#include <string.h>

int main(void)
{
    char product_name[50] = "Gaming";
    char product_type[] = " Laptop";

    strcat(product_name, product_type);

    printf("%s\\n", product_name);

    return 0;
}
\`\`\`

Output:

\`\`\`text
Gaming Laptop
\`\`\`

The destination array must have enough remaining capacity for the appended characters and the final null terminator.

### Summary

| Function | Purpose |
|---|---|
| \`strlen()\` | Measures string length |
| \`strcmp()\` | Compares strings |
| \`strcpy()\` | Copies a string |
| \`strcat()\` | Appends one string to another |
| \`strcspn()\` | Finds the first character matching a set |

## 7. Character manipulation with \`ctype.h\`

C provides the \`ctype.h\` library:

\`\`\`c
#include <ctype.h>
\`\`\`

| Function | Purpose |
|---|---|
| \`isalpha()\` | Checks whether a character is a letter |
| \`isdigit()\` | Checks whether a character is a digit |
| \`isalnum()\` | Checks whether a character is a letter or digit |
| \`isspace()\` | Checks for whitespace |
| \`toupper()\` | Converts a character to uppercase |
| \`tolower()\` | Converts a character to lowercase |

Example:

\`\`\`c
#include <stdio.h>
#include <ctype.h>

int main(void)
{
    char category = 'e';

    category = (char) toupper((unsigned char) category);

    printf("Category: %c\\n", category);

    return 0;
}
\`\`\`

Output:

\`\`\`text
Category: E
\`\`\`

The character-classification and conversion functions require either \`EOF\` or a value representable as \`unsigned char\`. The cast avoids undefined behavior when a plain \`char\` has a negative value.

### Processing a complete string

\`\`\`c
#include <stdio.h>
#include <ctype.h>

int main(void)
{
    char product_name[] = "gaming laptop";

    for (int i = 0; product_name[i] != '\\0'; i++)
    {
        product_name[i] =
            (char) toupper((unsigned char) product_name[i]);
    }

    printf("%s\\n", product_name);

    return 0;
}
\`\`\`

Output:

\`\`\`text
GAMING LAPTOP
\`\`\`

The loop continues until it reaches the null terminator.

## 8. Passing strings to functions

We can pass a string to a function in a similar way to passing an array.

\`\`\`c
#include <stdio.h>

void display_product_name(char name[]);

int main(void)
{
    char product_name[] = "Gaming Laptop";

    display_product_name(product_name);

    return 0;
}

void display_product_name(char name[])
{
    printf("Product: %s\\n", name);
}
\`\`\`

A string parameter is adjusted to a pointer parameter. The function does not automatically know the array's capacity.

We can also write a function that counts characters:

\`\`\`c
int count_characters(char name[])
{
    int count = 0;

    while (name[count] != '\\0')
    {
        count++;
    }

    return count;
}
\`\`\`

The standard \`strlen()\` function already performs this operation, but writing our own version helps us understand string traversal.

## 9. Guided lab — Product Registration and Search

### Requirements

1. Accept up to 100 products.
2. Read product names, including spaces.
3. Store product names in a two-dimensional character array.
4. Store quantities in an integer array.
5. Display all registered products.
6. Search for a product by exact name.
7. Report whether the product exists.

### Complete program

Save this file as \`product_registry.c\`.

\`\`\`c
#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50

int read_line(char text[], size_t capacity);

void discard_input_line(void);

void display_products(
    char names[][MAX_NAME_LENGTH],
    int quantities[],
    int size
);

int find_product(
    char names[][MAX_NAME_LENGTH],
    int size,
    const char target[]
);


int main(void)
{
    char product_names[MAX_PRODUCTS][MAX_NAME_LENGTH];

    int quantities[MAX_PRODUCTS];

    int product_count;

    char search_name[MAX_NAME_LENGTH];

    printf("=== PRODUCT REGISTRY ===\\n");

    printf("Enter number of products (1-100): ");

    if (scanf("%d", &product_count) != 1)
    {
        printf("Invalid product count.\\n");
        return 1;
    }

    discard_input_line();

    if (product_count < 1 || product_count > MAX_PRODUCTS)
    {
        printf("Product count is outside the permitted range.\\n");
        return 1;
    }

    for (int i = 0; i < product_count; i++)
    {
        printf("\\nEnter product %d name: ", i + 1);

        if (!read_line(product_names[i], MAX_NAME_LENGTH))
        {
            printf("Invalid or excessively long product name.\\n");
            return 1;
        }

        printf("Enter product quantity: ");

        if (scanf("%d", &quantities[i]) != 1)
        {
            printf("Invalid quantity.\\n");
            return 1;
        }

        discard_input_line();

        if (quantities[i] < 0)
        {
            printf("Quantity cannot be negative.\\n");
            return 1;
        }
    }

    printf("\\n=== REGISTERED PRODUCTS ===\\n");

    display_products(product_names, quantities, product_count);

    printf("\\nEnter a product name to search: ");

    if (!read_line(search_name, MAX_NAME_LENGTH))
    {
        printf("Invalid search name.\\n");
        return 1;
    }

    int result = find_product(
        product_names,
        product_count,
        search_name
    );

    if (result != -1)
    {
        printf("\\nProduct found!\\n");
        printf("Name: %s\\n", product_names[result]);
        printf("Quantity: %d\\n", quantities[result]);
        printf("Array index: %d\\n", result);
    }
    else
    {
        printf("\\nProduct not found.\\n");
    }

    return 0;
}


int read_line(char text[], size_t capacity)
{
    if (fgets(text, (int) capacity, stdin) == NULL)
    {
        return 0;
    }

    size_t newline_position = strcspn(text, "\\n");

    if (text[newline_position] == '\\n')
    {
        text[newline_position] = '\\0';
    }
    else
    {
        int next_character = getchar();

        if (next_character != '\\n' && next_character != EOF)
        {
            while (
                next_character != '\\n' &&
                next_character != EOF
            )
            {
                next_character = getchar();
            }

            return 0;
        }
    }

    return text[0] != '\\0';
}


void discard_input_line(void)
{
    int character;

    while ((character = getchar()) != '\\n' && character != EOF)
    {
        /* Discard remaining characters in the input line. */
    }
}


void display_products(
    char names[][MAX_NAME_LENGTH],
    int quantities[],
    int size
)
{
    for (int i = 0; i < size; i++)
    {
        printf(
            "Product %d: %s | Quantity: %d\\n",
            i + 1,
            names[i],
            quantities[i]
        );
    }
}


int find_product(
    char names[][MAX_NAME_LENGTH],
    int size,
    const char target[]
)
{
    for (int i = 0; i < size; i++)
    {
        if (strcmp(names[i], target) == 0)
        {
            return i;
        }
    }

    return -1;
}
\`\`\`

### Example execution

\`\`\`text
=== PRODUCT REGISTRY ===
Enter number of products (1-100): 3

Enter product 1 name: Gaming Laptop
Enter product quantity: 15

Enter product 2 name: Wireless Mouse
Enter product quantity: 40

Enter product 3 name: Mechanical Keyboard
Enter product quantity: 20

=== REGISTERED PRODUCTS ===
Product 1: Gaming Laptop | Quantity: 15
Product 2: Wireless Mouse | Quantity: 40
Product 3: Mechanical Keyboard | Quantity: 20

Enter a product name to search: Wireless Mouse

Product found!
Name: Wireless Mouse
Quantity: 40
Array index: 1
\`\`\`

### Compile and run

\`\`\`powershell
gcc -std=c17 -Wall -Wextra -Wpedantic product_registry.c -o product_registry.exe
\`\`\`

\`\`\`powershell
.\\product_registry.exe
\`\`\`

### Understanding the architecture

A two-dimensional character array:

\`\`\`c
char product_names[MAX_PRODUCTS][MAX_NAME_LENGTH];
\`\`\`

can be understood as a collection of rows, with each row holding one product name.

- The first dimension represents the product.
- The second dimension represents the characters in that product's name.

The separate array \`int quantities[MAX_PRODUCTS]\` stores the quantity for each product. The product name and quantity share the same index.

This is a temporary learning design. On Day 10, structures will give us a better way to group related attributes into one product record.

### Understanding product search

\`\`\`c
if (strcmp(names[i], target) == 0)
{
    return i;
}
\`\`\`

The function compares each stored name against the search term.

- If a match is found, it returns the array index.
- If no match is found, it returns \`-1\`.

This is a basic example of linear search. We will study searching and sorting algorithms in greater depth on Day 12.

## 10. Independent exercises

Complete these without copying the guided program.

1. **Character declaration:** Declare a character variable and display it.
2. **String declaration:** Create a string containing your favourite programming language and display it.
3. **String length:** Use \`strlen()\` to determine the length of a product name.
4. **String comparison:** Compare two product names using \`strcmp()\`.
5. **String copying:** Copy one product name into another character array using \`strcpy()\`.
6. **String concatenation:** Combine a product brand and model name using \`strcat()\`.
7. **Character conversion:** Convert a lowercase string into uppercase using \`toupper()\`.
8. **Character counting:** Write a function that counts the number of characters in a string without using \`strlen()\`.

### Additional challenge — Product Registry Extension

Extend the guided application to:

- Register product names and quantities.
- Search for a product by exact name.
- Display the product's quantity when found.
- Count how many product names contain a particular character.
- Display the longest product name.
- Reject empty product names.

Do not use structures yet. We will introduce them on Day 10.

## 11. Capstone connection

Our Inventory Management System now has the foundations for handling both numerical and textual information.

| Information | Current representation |
|---|---|
| Product name | Character array |
| Product quantity | Integer |
| Product collection | Arrays |
| Product display | Functions |
| Product search | String comparison |

On Day 10, we will introduce structures, enums, and unions, with particular emphasis on structures. We will use structures to represent a product as one logical record containing its name, quantity, and other attributes.

## 12. Assessment checklist

Before considering Day 9 complete, you should be able to:

- [ ] Explain the difference between a character and a string.
- [ ] Explain the null terminator.
- [ ] Declare and initialize character arrays.
- [ ] Explain why \`scanf("%s")\` does not read an entire line.
- [ ] Read text using \`fgets()\`.
- [ ] Remove a newline from a string.
- [ ] Use \`strlen()\` and \`strcmp()\`.
- [ ] Use \`strcpy()\` and \`strcat()\` safely.
- [ ] Manipulate characters using \`ctype.h\`.
- [ ] Pass strings to functions.
- [ ] Explain a two-dimensional character array.
- [ ] Build and run the Product Registry.
- [ ] Complete the independent exercises.

**Completion rule:** publishing the lesson does not automatically complete Day 9. Practical implementation, exercise review, and assessment are required.

## 13. Repository structure

\`\`\`text
day-09/
├── README.md
├── examples/
│   └── product_registry.c
├── exercises/
│   └── README.md
└── project/
    └── README.md
\`\`\`

---

## Lesson navigation

[← Day 8](../day-08/README.md) · [Day 10 →](../day-10/README.md)
