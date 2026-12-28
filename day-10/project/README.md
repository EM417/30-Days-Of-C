# Day 10 Project — Structured Inventory Records

## Objective

Refactor the inventory data model so that each product is represented by one `struct Product` record instead of parallel arrays.

## Required product model

Your record must contain:

- Positive product ID.
- Product name.
- Non-negative quantity.
- Non-negative unit price.
- Product category represented by an enum.

## Required behaviour

1. Register between 1 and 100 products.
2. Read and validate each product's fields.
3. Store products in an array of structures.
4. Display all registered products.
5. Calculate and display the total inventory value.
6. Search for a product by ID and report whether it exists.
7. Separate repeated operations into functions.

## Engineering constraints

- Use C17.
- Use meaningful names and consistent formatting.
- Compile with `gcc -std=c17 -Wall -Wextra -Wpedantic`.
- Check input operations before using the values they are expected to produce.
- Do not use dynamic memory allocation yet; it is covered later.
- Do not treat publication of this specification as evidence that the project is complete.

## Acceptance checklist

- [ ] Product data is grouped in a structure.
- [ ] Category is represented by an enum.
- [ ] Multiple records are stored in an array of structures.
- [ ] Invalid count, ID, quantity, price, name, and category input is rejected.
- [ ] All records are displayed correctly.
- [ ] Total inventory value is calculated correctly.
- [ ] Search returns the correct product or a not-found result.
- [ ] Repeated operations are implemented as functions.
- [ ] Program compiles without warnings under the specified command.
- [ ] The learner can explain the structure, enum, and pointer-based member access used.

## Suggested extension work

After the required version works, reject duplicate IDs, count zero-stock products, find the highest-priced product, and implement quantity updates by ID.
