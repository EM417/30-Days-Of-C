# Day 11 Project — Inventory Pointer Operations

## Objective

Extend the structured inventory model by implementing functions that access and modify product records through pointers.

## Required data model

Use a product structure containing:

- Product ID.
- Product name.
- Quantity.
- Unit price.

## Required behaviour

1. Create at least two product records.
2. Display a product through a pointer to const structure.
3. Update a product's quantity through a structure pointer.
4. Increase another product's quantity through a structure pointer.
5. Swap the quantities of two products using pointers to integers.
6. Display the updated records.
7. Explain which objects are modified and why the changes remain visible in the caller.

## Engineering constraints

- Use C17.
- Compile with `gcc -std=c17 -Wall -Wextra -Wpedantic`.
- Use meaningful pointer and variable names.
- Initialize pointers before use.
- Check pointers for null before dereferencing when a function can receive a null pointer.
- Do not use dynamic memory allocation yet.

## Acceptance checklist

- [ ] Product records use the Day 10 structure model.
- [ ] Functions receive pointers where modification of the caller's object is required.
- [ ] The arrow operator is used correctly for structure pointers.
- [ ] The swap function changes both original quantities.
- [ ] The display function uses a pointer to const structure.
- [ ] Program compiles without warnings under the specified command.
- [ ] The learner can explain address-of and dereference operations.
- [ ] The learner can distinguish a pointer variable from the object it points to.

## Suggested extensions

- Write a function that updates a product by ID.
- Write a function that returns the larger of two pointed-to quantities.
- Add validation for negative quantity updates.
