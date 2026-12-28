# Day 8 — Capstone Project Connection

## Objective

Extend the inventory processor so that it can store and analyze quantities for multiple products using an array.

## Required behavior

The program should:

1. Accept a product count from 1 to 100.
2. Store each product quantity in an integer array.
3. Reject quantities outside the permitted range of 0 to 1,000,000.
4. Display all registered quantities.
5. Calculate the total quantity.
6. Calculate the average quantity.
7. Find the highest quantity.

## Guided implementation

Build the Inventory Quantity Manager from the Day 8 lesson and save it as:

\`day-08/examples/inventory_arrays.c\`

The guided implementation uses these function interfaces:

\`\`\`c
void display_quantities(int quantities[], int size);

long long calculate_total(int quantities[], int size);

double calculate_average(int quantities[], int size);

int find_highest_quantity(int quantities[], int size);
\`\`\`

## Acceptance checks

- The program compiles as C17 with \`-Wall -Wextra -Wpedantic\`.
- The product count is validated before the array is accessed.
- Every entered quantity is validated.
- All valid elements are displayed.
- The total and average are correct.
- The highest quantity is identified correctly.
- The array is never accessed outside its valid range.
- The learner can explain zero-based indexing and array traversal.
- The learner can explain why the array size is passed to functions separately.

## Engineering objective

Arrays organize collections of same-typed values. Functions organize operations on those values. The objective is to combine both concepts into a program that is easier to extend and maintain.

**Project status:** this is a learning milestone, not a completed capstone feature. Practical implementation and assessment remain pending.

## Next integration

Day 9 introduces strings and character manipulation. Day 10 introduces structures, allowing related product attributes to be grouped into records.
