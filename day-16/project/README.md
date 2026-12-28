# Day 16 Project — Recursive Inventory Analyzer

## Objective

Build an inventory analyzer that uses recursive functions to process an array of product records.

## Product data model

Each product contains:
- Product ID.
- Product name.
- Quantity in stock.

## Required functionality

1. Calculate total inventory quantity recursively.
2. Find a product by ID recursively.
3. Count product types with available stock recursively.
4. Display all product records recursively.

## Engineering requirements

- Use C17.
- Pass arrays with their element count.
- Use a valid base case in every recursive function.
- Ensure each recursive call progresses toward the base case.
- Validate indexes and input constraints in extensions.
- Consider integer overflow and maximum recursion depth.
- Compile with `gcc -std=c17 -Wall -Wextra -Wpedantic`.

## Acceptance checklist

- [ ] Calculate total quantity recursively.
- [ ] Search for a product ID recursively.
- [ ] Count products with available stock recursively.
- [ ] Display all products recursively.
- [ ] Explain the base case of each function.
- [ ] Explain how each recursive call reduces or advances the problem.
- [ ] Explain how recursive calls use the call stack.
- [ ] Compare recursive and iterative implementations.

## Test scenarios

1. Process an array containing several products.
2. Search for an ID in the first position.
3. Search for an ID in the last position.
4. Search for an ID that does not exist.
5. Process an empty range (count zero) using a valid array argument where required.
6. Test products with zero and positive quantities.

## Suggested extensions

- Find the product with the highest quantity recursively.
- Calculate total inventory value recursively.
- Count products with zero stock recursively.
- Display products in reverse order recursively.
- Compare recursive and iterative performance for increasing input sizes.
