# Day 4 — Inventory Management System Project Notes

## Objective

Make the inventory application interactive by receiving product information from the user and displaying the registered details.

## Required input fields

| Field | Data type | Input conversion |
|---|---|---|
| Product ID | `int` | `%d` |
| Quantity | `int` | `%d` |
| Price | `double` | `%lf` |
| Category | `char` | ` %c` |

## Required behavior

1. Prompt the user for each product field.
2. Read each value using `scanf()`.
3. Check whether each input conversion succeeds.
4. Display the captured product details.
5. Format the price to two decimal places.

## Engineering notes

- Include `<stdio.h>` to use `printf()` and `scanf()`.
- Use `&variable` when passing the address of an ordinary variable to `scanf()`.
- Use `%lf` to read a `double` with `scanf()`.
- Use a leading space in the `scanf(" %c", ...)` format to skip pending whitespace.
- Use a field width with `%s` to prevent reading beyond a character array's capacity.
- Check the return value of `scanf()`; it reports the number of successful assignments.

## Current deliverable

- Complete `product_registration.c`.
- Test valid and invalid input.
- Complete the independent exercises.
- Explain why `scanf()` needs an address for ordinary variables.

**Status:** Project notes published; implementation and review pending.
