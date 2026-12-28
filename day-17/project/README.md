# Day 17 Project — Dynamic Inventory Registry

## Objective

Build an inventory registry in which each product is stored in a dynamically allocated node in a singly linked list.

## Product data model

Each node stores:
- Product ID.
- Product name.
- Quantity.
- Pointer to the next product node.

## Required functionality

1. Add a product to the end of the list.
2. Display all products.
3. Search for a product by ID.
4. Delete a product by ID.
5. Calculate total inventory quantity.
6. Release all nodes before program termination.

## Engineering requirements

- Use C17.
- Check every allocation result.
- Initialize all node members.
- Prevent duplicate product IDs.
- Update links before freeing a removed node.
- Never dereference a freed node.
- Free the complete list during cleanup.
- Compile with `gcc -std=c17 -Wall -Wextra -Wpedantic`.

## Acceptance checklist

- [ ] Add multiple products.
- [ ] Display all products.
- [ ] Search for an existing product.
- [ ] Handle a product that does not exist.
- [ ] Reject duplicate IDs.
- [ ] Delete the head node.
- [ ] Delete a middle or final node.
- [ ] Handle an empty list.
- [ ] Calculate total quantity.
- [ ] Free all remaining nodes.

## Test scenarios

1. Start with an empty inventory.
2. Add one product.
3. Add several products.
4. Attempt to add a duplicate ID.
5. Search for the first and last product.
6. Search for an unknown ID.
7. Delete the head.
8. Delete a non-head node.
9. Delete the only node and verify the list becomes empty.
10. Exit with several nodes still allocated and verify cleanup releases them.

## Extension

Implement a linked-list stack and queue as separate exercises. Do not use a different underlying structure for these implementations in this lesson:

- Stack: head pointer represents the top; push and pop operate at the head.
- Queue: maintain front and rear pointers; enqueue at the rear and dequeue at the front.

## Complexity discussion

Document the time complexity of each operation and explain why the queue requires both front and rear pointers to achieve constant-time enqueue and dequeue.
