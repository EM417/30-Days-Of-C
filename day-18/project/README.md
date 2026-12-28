# Day 18 Project — Hash-Based Inventory Registry

## Goal
Build an inventory registry that locates products by ID using a hash table with **separate chaining**. Every bucket points to a linked list of product records.

## Data model
Each product contains a positive unique integer ID, a non-empty name in a fixed-size character array, a nonnegative quantity, and a pointer to the next product in the same bucket. Use a fixed-size array of bucket-head pointers, initialized to NULL.

## Required operations
1. Insert a product and reject duplicate IDs.
2. Search by product ID.
3. Update the quantity of an existing product.
4. Delete by ID and free the node.
5. Display each bucket and its chain.
6. Count products.
7. Calculate and display load factor.
8. Free every remaining node during cleanup.

## Input and memory requirements
- Accept positive IDs only.
- Reject empty or overlong names; do not silently truncate.
- Reject negative quantities.
- Check every allocation.
- Free deleted nodes immediately.
- Ensure all remaining nodes are freed before exit.

## Required tests
Demonstrate two distinct IDs mapping to one bucket; successful insertion and duplicate rejection; successful and unsuccessful search; quantity update; deletion of head and later chain nodes; deletion of a missing ID; correct count and load factor; cleanup of empty and populated tables.

## Constraints
- C17.
- Separate chaining only; do not substitute open addressing.
- Fixed capacity for the required version.
- Resizing is optional after the required implementation works.
- Compile with warnings enabled:

~~~bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g *.c -o inventory_registry
~~~

Run the command from the directory containing the project source files, or adapt it to your file layout.

## Deliverables
- Source code.
- README explaining the hash function and collision strategy.
- Test cases and observed results.
- Short comparison of hash lookup with the Day 17 linked-list implementation.

## Definition of done
All required operations work; collision cases are tested; invalid input is rejected; memory is released; and you can explain average-case and worst-case complexity.
