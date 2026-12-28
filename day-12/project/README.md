# Day 12 Project — Interactive Inventory Search and Sorting

## Objective

Build a menu-driven inventory application that accepts product records from the user and supports searching and sorting.

## Data model

Use a product structure containing:
- Product ID.
- Product name.
- Quantity.
- Unit price.

## Required menu operations

1. Add product.
2. Display inventory.
3. Search using linear search.
4. Search using binary search.
5. Sort by product ID.
6. Sort by price.
7. Exit.

## Required engineering behaviour

- Accept product names containing spaces.
- Validate IDs, quantities, and prices.
- Reject duplicate product IDs.
- Reject invalid menu choices and invalid numeric input.
- Enforce a fixed capacity of 100 records for this version.
- Search unsorted data using linear search.
- Ensure records are sorted by ID before binary search.
- Sort complete structures rather than individual fields.
- Display clear messages for missing products and empty inventory.

## Implementation requirements

- Use C17.
- Compile with `gcc -std=c17 -Wall -Wextra -Wpedantic`.
- Use functions to separate input, search, sorting, and display operations.
- Use arrays and structures from earlier lessons.
- Use pointers where a function must modify the caller's product count.
- Use `fgets()`, `strtol()`, and `strtod()` for line-based input and conversion.
- Do not introduce dynamic memory allocation yet.

## Acceptance checklist

- [ ] Accept product details from the user.
- [ ] Validate IDs, quantities, and prices.
- [ ] Reject duplicate IDs.
- [ ] Display all stored products.
- [ ] Search using linear search.
- [ ] Search using binary search.
- [ ] Sort complete product records by ID.
- [ ] Sort complete product records by price.
- [ ] Handle invalid menu selections.
- [ ] Handle empty inventory.
- [ ] Compile without warnings.
- [ ] Explain the algorithms and their complexity.

## Test scenarios

1. Add two or more products with different IDs.
2. Enter a product name containing spaces.
3. Attempt to add a duplicate ID.
4. Search for an existing product using linear search.
5. Search for an existing product using binary search.
6. Search for a nonexistent ID.
7. Sort by ID and inspect the complete records.
8. Sort by price and verify each product's fields remain associated.
9. Enter invalid text where a number is expected.
10. Attempt to display an empty inventory.

## Suggested extensions

- Search by product name.
- Sort by quantity.
- Add descending-order sorting.
- Count comparisons made by each algorithm.
- Add persistent storage in a later lesson, after file I/O is introduced.
