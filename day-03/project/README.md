# Day 3 — Inventory Management System Project Notes

## Objective

Use C operators and expressions to calculate inventory changes and sales revenue.

## Example input values

| Attribute | Value |
|---|---:|
| Initial stock | 50 |
| Products sold | 12 |
| Products received | 20 |
| Unit price | 750.50 |

## Required calculations

1. Remaining stock = initial stock - products sold.
2. Updated stock = remaining stock + products received.
3. Sales revenue = products sold × unit price.
4. Stock condition = whether updated stock is greater than 10.

## Expected results

| Calculated value | Result |
|---|---:|
| Remaining stock | 38 |
| Updated stock | 58 |
| Sales revenue | 9006.00 |
| Stock above 10 | True (1) |

## Engineering notes

- Integer division discards the fractional part when both operands are integers.
- Use floating-point operands when a fractional result is required.
- The modulo operator works with integer operands.
- Avoid division or modulo by zero.
- Comparison expressions produce an integer result of 0 or 1 in C.
- Use parentheses to make complex expressions easier to read.

## Current deliverable

- Complete `inventory_calculations.c`.
- Modify the stock and sales inputs and verify the resulting calculations.
- Complete the independent exercises.
- Explain the difference between assignment and comparison.

**Status:** Project notes published; implementation and review pending.
