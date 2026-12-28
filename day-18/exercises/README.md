# Day 18 Exercises — Hash Tables and Efficient Lookup

Complete the exercises in order. Write and run your own C programs.

## A. Understanding
1. Define key, hash function, bucket, and collision.
2. Why can different keys map to one bucket?
3. With capacity 10 and key modulo capacity, calculate buckets for 104, 114, 125, and 230.
4. Explain separate chaining.
5. Why is a linked list suitable for a bucket chain?
6. Explain average-case O(1) and worst-case O(N) lookup.

## B. Hashing and collisions
7. Write a function mapping a nonnegative key to a bucket, given positive capacity.
8. Print bucket indexes for five product IDs.
9. Find three distinct positive IDs that map to bucket 3 in a capacity-10 table.
10. Explain what goes wrong if capacity is zero.

## C. Implement the operations
11. Implement a hash table as an array of linked-list head pointers.
12. Implement insertion and reject duplicate IDs.
13. Implement search, returning a product pointer or NULL.
14. Implement deletion; test head, middle, tail, and missing IDs.
15. Write cleanup that frees every node in every bucket.

## D. Engineering challenge — Hash-Based Inventory Registry
Extend the guided example to add, search, update quantity, delete, display all chains, count products, calculate load factor, and report collision count or longest chain. Free all allocated memory before exit.

### Optional advanced extension
Implement resizing: allocate a larger bucket array and redistribute existing nodes. Attempt this only after the fixed-capacity version passes its tests.

## Completion evidence
Keep source code, a short explanation of the collision strategy, and tests demonstrating collisions, duplicate rejection, successful/unsuccessful search, deletion, and cleanup.
