# Day 17 — Linked Lists, Stacks, and Queues

**Phase III — Memory and Data Structures**  
**Language:** C17  
**Estimated learning time:** 3–4 hours  
**Practical project:** Dynamic Inventory Registry

## 1. Learning objectives

By the end of this lesson, you should be able to:

1. Explain why linked lists are useful.
2. Describe nodes, links, and the head pointer.
3. Create and traverse a singly linked list.
4. Insert, search for, and delete nodes.
5. Manage dynamically allocated nodes safely.
6. Explain the LIFO and FIFO access patterns.
7. Implement a stack and a queue using linked lists.
8. Compare arrays and linked lists at a high level.
9. Apply linked structures to an inventory registry.

## 2. Why linked lists?

An ordinary array stores elements in contiguous memory and provides fast indexed access. Its capacity is fixed at declaration; a dynamically allocated array can be resized, but resizing may require a new allocation and copying.

A linked list stores each element in a separately allocated node. Each node contains data and a pointer to the next node. Nodes do not need to occupy adjacent memory locations.

This structure allows nodes to be added or removed without shifting every later element. The trade-off is extra pointer memory and slower access by position.

## 3. Nodes and the head pointer

A singly linked-list node can be declared as:

```c
struct Node
{
    int data;
    struct Node *next;
};
```

- `data` stores the value.
- `next` stores the address of the next node.
- `NULL` means there is no next node.
- The `head` pointer stores the address of the first node.

A list containing three values:

```text
head
 |
 v
[10 | next] -> [20 | next] -> [30 | NULL]
```

The final node points to `NULL`. An empty list has `head == NULL`.

## 4. Creating a node dynamically

```c
struct Node *new_node = malloc(sizeof *new_node);

if (new_node == NULL)
{
    /* Allocation failed. */
}
```

`malloc` requests memory and returns its address, or `NULL` if allocation fails. After a successful allocation, initialize every member before using it.

The arrow operator accesses a structure member through a pointer:

```c
new_node->data = 10;
new_node->next = NULL;
```

When a node is no longer needed, release it with `free`. Every successfully allocated node must have a clear owner and a corresponding release.

See [create_node.c](examples/create_node.c).

## 5. Traversing a linked list

Traversal means visiting nodes one after another.

```c
const struct Node *current = head;

while (current != NULL)
{
    printf("%d\\n", current->data);
    current = current->next;
}
```

The pointer moves forward through the list. For a list of N nodes, a complete traversal takes O(N) time.

See [linked_list_traversal.c](examples/linked_list_traversal.c).

## 6. Inserting nodes

### Insert at the beginning

To insert before the current first node:

1. Allocate and initialize a new node.
2. Make its `next` pointer refer to the old head.
3. Update the head to refer to the new node.

The operation takes O(1) time.

A function that changes the caller's head pointer receives its address:

```c
int push_front(struct Node **head, int value);
```

The parameter is a pointer to a pointer. This lets the function update the original pointer.

### Insert at the end

To append a node:

1. Allocate and initialize the new node with `next = NULL`.
2. If the list is empty, make the new node the head.
3. Otherwise traverse to the last node and connect it to the new node.

Without a tail pointer, appending takes O(N) time.

See [linked_list_insertion.c](examples/linked_list_insertion.c).

## 7. Searching and deleting nodes

### Search

Start at the head and compare each node's data with the target. Stop when the value is found or the pointer reaches `NULL`.

A general search takes O(N) time.

### Delete

Deletion must preserve the links and release the removed node:

1. Find the node to remove and retain the link that points to it.
2. Redirect that link to the removed node's successor.
3. Free the removed node.

The head node is a special case because the head pointer itself must change. The example handles both the head and non-head cases.

See [linked_list_search.c](examples/linked_list_search.c) and [linked_list_deletion.c](examples/linked_list_deletion.c).

## 8. Stack — LIFO

A stack follows **Last In, First Out (LIFO)**. The last value added is the first value removed.

Think of a stack of plates: add a plate to the top and remove a plate from the top.

Core operations:

| Operation | Meaning |
|---|---|
| Push | Add an item to the top |
| Pop | Remove the top item |
| Peek | Inspect the top item without removing it |
| Is empty | Check whether the stack has no items |

We will implement the stack using a linked list. Its top pointer is the list's head:

- Push inserts at the head.
- Pop removes from the head.
- Peek reads the head's value.

Push and pop both take O(1) time. See [stack_linked_list.c](examples/stack_linked_list.c).

## 9. Queue — FIFO

A queue follows **First In, First Out (FIFO)**. The first value added is the first value removed.

Think of a line of customers: new arrivals join at the rear, and service happens at the front.

Core operations:

| Operation | Meaning |
|---|---|
| Enqueue | Add an item at the rear |
| Dequeue | Remove an item from the front |
| Front | Inspect the first item |
| Is empty | Check whether the queue has no items |

A linked-list queue maintains two pointers:

- `front` points to the first node.
- `rear` points to the last node.

Enqueue connects a new node at the rear. Dequeue removes the front node. With both pointers maintained correctly, both operations take O(1) time.

An important edge case occurs when the final node is removed: both `front` and `rear` must become `NULL`.

See [queue_linked_list.c](examples/queue_linked_list.c).

## 10. Arrays and linked lists compared

| Property | Array | Singly linked list |
|---|---|---|
| Memory layout | Contiguous elements | Separately allocated nodes |
| Access by index | O(1) | O(N) |
| Insert at beginning | O(N) due to shifting | O(1) |
| Append | O(1) when capacity is available | O(N) without a tail pointer |
| Remove first element | O(N) due to shifting | O(1) |
| Per-element overhead | Usually no link pointer | One next pointer |

Neither structure is universally better. Arrays are often more memory-efficient and cache-friendly. Linked lists are useful when frequent insertions and removals at known positions matter.

## 11. Guided project — Dynamic Inventory Registry

Build a small inventory registry whose product records are nodes in a singly linked list.

Each node contains:

```c
struct Product
{
    int id;
    char name[50];
    int quantity;
    struct Product *next;
};
```

Required operations:

1. Add a product to the end of the list.
2. Display every product.
3. Search for a product by ID.
4. Delete a product by ID.
5. Calculate total inventory quantity.
6. Free every node before the program exits.

The complete example is [dynamic_inventory.c](examples/dynamic_inventory.c).

### Ownership rule

The list owns every node connected to its head. When a product is deleted, its node is freed. When the application exits, traverse the list, save each node's next pointer, free the current node, and continue. Do not access a node after freeing it.

## 12. Independent exercises

### Understanding

1. What is a node?
2. What does the `next` pointer represent?
3. What does `NULL` mean in a linked list?
4. Why does a function that changes the head receive `struct Node **head`?
5. Why must allocated nodes eventually be freed?

### Linked lists

6. Write a function that creates and initializes a node.
7. Insert a node at the beginning.
8. Append a node at the end.
9. Search for a value.
10. Delete a node by value, including the case where it is the head.

### Stacks and queues

11. Implement a stack using a linked list.
12. Implement a queue using a linked list.
13. Explain the difference between LIFO and FIFO.
14. Explain what must happen to both queue pointers when the final node is dequeued.

### Engineering challenge

Extend the Dynamic Inventory Registry with:

- Product updates.
- Duplicate ID prevention.
- Product count.
- Safe cleanup.
- A menu-driven interface.

For each operation, test an empty list, a one-node list, and a list containing several nodes where relevant.

## 13. Assessment checklist

- [ ] Explain nodes, links, and the head pointer.
- [ ] Create and traverse a singly linked list.
- [ ] Insert at the beginning and end.
- [ ] Search for and delete a node.
- [ ] Handle an empty list and a one-node list.
- [ ] Check allocation failures.
- [ ] Release all allocated nodes.
- [ ] Implement a linked-list stack.
- [ ] Implement a linked-list queue.
- [ ] Explain LIFO, FIFO, and operation complexity.

## 14. Connection to the next lesson

**Day 18 — Hash Tables and Efficient Lookup** introduces a data structure designed to make key-based lookup efficient on average. We will compare its behavior with the linear search used in linked lists.

## Completion rule

Publishing the lesson does not mark Day 17 complete. Completion requires implementing the practical project, attempting the exercises, reviewing the results, and demonstrating the expected competencies.

---

## Lesson navigation

[← Day 16](../day-16/README.md) · [Day 18 →](../day-18/README.md)
