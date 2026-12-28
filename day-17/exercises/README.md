# Day 17 Exercises — Linked Lists, Stacks, and Queues

Complete these independently. Compile with:

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic source.c -o program
```

## Understanding

1. What is a node?
2. What does the `next` pointer represent?
3. What does `NULL` mean in a linked list?
4. Why does a function that changes the head receive `struct Node **head`?
5. Why must allocated nodes eventually be freed?

## Linked lists

6. Write a function that creates and initializes a node.
7. Insert a node at the beginning.
8. Append a node at the end.
9. Search for a value.
10. Delete a node by value, including the case where it is the head.

## Stacks and queues

11. Implement a stack using a linked list.
12. Implement a queue using a linked list.
13. Explain the difference between LIFO and FIFO.
14. Explain what must happen to both queue pointers when the final node is dequeued.

## Engineering challenge

Extend the Dynamic Inventory Registry with:

- Product updates.
- Duplicate ID prevention.
- Product count.
- Safe cleanup.
- A menu-driven interface.

For each operation, test an empty list, a one-node list, and a list containing several nodes where relevant.

## Submission expectations

For each implementation, retain:
- C source code.
- Successful compiler output or notes about warnings.
- Test cases and observed output.
- A short explanation of allocation, pointer updates, and memory ownership.
