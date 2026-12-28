# Day 9 — Capstone Project Connection

## Objective

Extend the inventory processor so it can store product names and quantities, display product records, and search for a product by exact name.

## Required behavior

1. Accept a product count from 1 to 100.
2. Read product names, including spaces.
3. Reject empty or overlong names.
4. Store names in a two-dimensional character array.
5. Store quantities in an integer array.
6. Reject invalid or negative quantities.
7. Display all registered products.
8. Search for a product by exact name.
9. Display the matching product's name, quantity, and array index, or report that it was not found.

## Guided implementation

Build the Product Registry from the Day 9 lesson and save it as:

\`day-09/examples/product_registry.c\`

The guided implementation introduces these function interfaces:

\`\`\`c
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
\`\`\`

## Acceptance checks

- The program compiles as C17 with \`-Wall -Wextra -Wpedantic\`.
- Product count is validated before array access.
- Product names containing spaces are read correctly.
- Empty and overlong names are rejected.
- Each accepted name is null-terminated.
- Quantities are validated.
- Product names and quantities remain associated by index.
- All registered products are displayed correctly.
- Exact-name search returns the correct index.
- A missing product is reported without invalid array access.
- The learner can explain the null terminator, \`strcmp()\`, and two-dimensional character arrays.

## Engineering objective

This milestone introduces textual data into the inventory system. Arrays hold the data, functions organize operations, and string comparison supports a basic linear search.

The separate name and quantity arrays are a temporary learning design. Day 10 introduces structures so related product attributes can be grouped into a single product record.

**Project status:** this is a learning milestone, not a completed capstone feature. Practical implementation and assessment remain pending.

## Next integration

Day 10 introduces structures, enums, and unions, with emphasis on representing a product as one logical record.
