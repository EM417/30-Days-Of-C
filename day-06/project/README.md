# Day 6 — Capstone Project Connection

## Objective

Use loops to process multiple product records in the Inventory Management System.

## Required behaviors

The Day 6 learning milestone should demonstrate that the program can:

1. Ask how many products will be registered.
2. Validate that the requested product count is between 1 and 100.
3. Accept a quantity for each product.
4. Reject negative quantities.
5. Classify each valid quantity by stock status.
6. Accumulate the total quantity across products.
7. Display a final summary.

## Guided implementation

Build the Multi-Product Inventory Processor from the Day 6 lesson and save it as:

`day-06/examples/inventory_processor.c`

Then complete the independent exercises. The additional challenge extends the processor by counting out-of-stock and critical-stock products.

## Acceptance checks

- The program compiles as C17 with `-Wall -Wextra -Wpedantic`.
- Product counts below 1 or above 100 are rejected.
- Each requested product quantity is read and displayed.
- Negative quantities are rejected.
- Stock statuses match the defined classification rules.
- The total quantity is accumulated and displayed correctly.
- The learner can explain the loop's initialization, condition, and update.
- The learner can explain why the accumulator is initialized to zero.

## Milestone 1

Day 6 concludes Phase I. The first milestone is a basic inventory program that accepts, processes, and displays product information.

**Project status:** publishing this learning material does not mean the milestone has been completed. Practical implementation and assessment remain pending.

## Next integration

Day 7 introduces functions, parameters, and return values. We will begin separating the program into reusable operations instead of keeping all behavior inside `main`.
