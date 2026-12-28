# Day 14 Project — Dynamic Inventory Manager

## Objective

Build an inventory application whose product capacity is determined at runtime using dynamic memory allocation.

## Product data model

Each product contains:
- Product ID.
- Product name.
- Quantity.

## Required functionality

1. Ask the user how many products they want to register.
2. Validate the requested capacity.
3. Allocate storage dynamically for the requested number of product structures.
4. Check whether allocation succeeded.
5. Accept and validate product information.
6. Reject duplicate product IDs.
7. Display all product records.
8. Calculate the total inventory quantity.
9. Release allocated memory before normal termination and on error paths after allocation.

## Engineering requirements

- Use C17.
- Use `malloc()` or `calloc()` for allocation.
- Use `free()` to release allocated storage.
- Check allocation results against `NULL`.
- Check that allocation-size multiplication cannot overflow.
- Do not access elements outside the allocated capacity.
- Keep the pointer that owns the allocation available until it is released.
- Compile with `gcc -std=c17 -Wall -Wextra -Wpedantic`.

## Acceptance checklist

- [ ] Accept a runtime-defined product capacity.
- [ ] Reject zero or invalid capacity.
- [ ] Guard allocation-size multiplication against overflow.
- [ ] Allocate an array of product structures.
- [ ] Detect allocation failure.
- [ ] Register product records.
- [ ] Reject duplicate IDs.
- [ ] Display all records.
- [ ] Calculate total quantity.
- [ ] Release memory on success.
- [ ] Release memory on error paths after allocation.
- [ ] Explain the difference between the pointer and allocated object.

## Test scenarios

1. Register one product.
2. Register several products.
3. Enter a product name containing spaces.
4. Attempt a duplicate ID.
5. Enter an invalid product ID.
6. Enter a negative quantity.
7. Enter an invalid quantity.
8. Request an unreasonably large capacity and verify safe rejection or allocation failure handling.

## Suggested extensions

- Add a function that receives the product pointer and capacity.
- Add a function that calculates total quantity.
- Add a function that searches by product ID and returns a pointer to the record.
- Introduce capacity growth with `realloc()` after the core allocation concepts are understood.
- Study ownership and memory lifetime in Day 15.
