# Day 7 — Capstone Project Connection

## Objective

Refactor the inventory processor into a modular program using functions.

## Required responsibilities

The program should separate these operations:

1. Validate the number of products.
2. Validate each product quantity.
3. Classify and display stock status.
4. Accumulate the total quantity.
5. Display the final inventory summary.

## Guided implementation

Build the Modular Inventory Processor from the Day 7 lesson and save it as:

`day-07/examples/inventory_functions.c`

The guided implementation uses these function interfaces:

```c
int is_valid_product_count(int count);

int is_valid_quantity(int quantity);

void display_stock_status(int quantity);

void display_inventory_summary(int product_count, long long total_quantity);
```

## Acceptance checks

- The program compiles as C17 with `-Wall -Wextra -Wpedantic`.
- Function prototypes are declared before their calls.
- Each function has a clear responsibility.
- Product count and quantity validation work correctly.
- Stock classification matches the established rules.
- The total quantity is calculated and displayed correctly.
- The learner can explain parameters, arguments, return types, and local scope.
- The learner can explain why changing a pass-by-value parameter does not change the caller's variable.

## Engineering objective

The goal is not merely to make the program run. The goal is to make its responsibilities easier to identify, test, reuse, and maintain.

**Project status:** this is a learning milestone, not a completed capstone feature. Practical implementation and assessment remain pending.

## Next integration

Day 8 introduces arrays. Arrays will let the application store and process collections of product data instead of handling each product only as a temporary input value.
