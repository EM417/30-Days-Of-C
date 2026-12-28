# Day 5 — Capstone Project Connection

## Objective

Apply conditional statements to the Inventory Management System.

## Required behaviors

The system will eventually need to:

1. Reject invalid product quantities, including negative values.
2. Identify products with zero stock.
3. Classify low and critical stock.
4. Approve a stock operation only when its conditions are satisfied.
5. Respond to menu choices such as adding, viewing, updating, and deleting products.

## Day 5 implementation task

Build the standalone Inventory Status Checker from the lesson. Then extend it with the classification rules from Exercise 6:

- 0: Out of stock
- 1–4: Critical stock
- 5–10: Low stock
- 11–50: Normal stock
- Above 50: High stock
- Negative values: Invalid quantity

Keep the input validation separate from the classification logic so that invalid values are not accidentally assigned a stock status.

## Acceptance checks

- The program compiles as C17 with `-Wall -Wextra -Wpedantic`.
- Negative quantities are rejected.
- Every classification boundary produces the correct status.
- Non-numeric input is detected.
- The learner can explain why the conditional branches are ordered as they are.

## Next integration

Day 6 introduces loops. The conditions developed here will then be used inside repeated workflows so the application can process multiple products and continue displaying a menu until the user chooses to exit.

**Project status:** this is a learning milestone, not a completed capstone feature.
